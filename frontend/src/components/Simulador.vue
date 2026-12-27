<script setup>
import { ref, shallowRef, onMounted, computed } from 'vue'
import GraficaSimulacion from './GraficaSimulacion.vue'
import BocadilloInformacion from './BocadilloInformacion.vue'
import JSZip from 'jszip'
import { saveAs } from 'file-saver';

const props = defineProps({
  modelo: {
    type: Object,
    required: true
  }, 
  parametrosIniciales: {
    type: Object,
    required: false
  }
})

const emit = defineEmits(['quitar-modelo', 'cambiar-pop'])

const vistaBarra = ref(true)
const irAPrevia = ref(true)
const cargando = ref(false)
const detalle = ref(null)
const grafica = ref(null)
const bocadillo = ref(null)
const descargando = ref(false)

const valoresPorDefecto = ref({})
const parametros = ref({})

const simulacionActual = shallowRef(null)
const simulacionAnterior = shallowRef(null)

const obtenerValorDefecto = (config) => {
  if (!config) return undefined
  if (config.multi) return config.valorDefecto ?? ''
  return config.valorDefecto
}

const crearParametrosIniciales = () =>
  Object.fromEntries(Object.entries(valoresPorDefecto.value).map(([clave, config]) => [clave, obtenerValorDefecto(config)]))

// Comprueba si el parámetro ha sido modificado con respecto a la simulación anterior
const cambioSimulado = (clave) => {
  if (!simulacionActual.value || !simulacionAnterior.value) return false
  return simulacionActual.value.parametros[clave] !== simulacionAnterior.value.parametros[clave]
}

// Comprueba si el parámetro ha sido modificado, pero todavía no simulado
const cambioParaSimular = (clave) => {
  if (!(clave in valoresPorDefecto.value)) return false
  const referencia = simulacionVisible.value ? simulacionVisible.value.parametros[clave] : obtenerValorDefecto(valoresPorDefecto.value[clave])
  return parametros.value[clave] !== referencia
}

// Comprueba si el botón de simular se puede pulsar (debe haber algún cambio respecto a los parámetros anteriores)
const puedeSimular = computed(() => {
  const claves = Object.keys(parametros.value)
  if (claves.length === 0) return false
  if (claves.some(parametroInvalido)) return false
  if (!simulacionActual.value || detalle.value) return true
  return claves.some((clave) => cambioParaSimular(clave))
})

const parametroInvalido = (clave) => {
  const valor = parametros.value[clave]
  if (valor === '' || valor === null || valor === undefined) return true
  if (!esMultiopcion(clave)) return typeof valor !== 'number' || !Number.isFinite(valor)
  return false
}

const simulacionVisible = computed(() => 
  irAPrevia.value ? simulacionActual.value : simulacionAnterior.value
)

const cambiosSegunDefecto = computed(() =>
  Object.keys(parametros.value).some((clave) => parametros.value[clave] !== obtenerValorDefecto(valoresPorDefecto.value[clave]))
)

const esMultiopcion = (clave) => Boolean(valoresPorDefecto.value[clave]?.multi)


// NOTA: Guardar el modelo en public/data ayuda a una mejor escalabilidad en el despliegue
onMounted(async () => {
  try {
    if (props.parametrosIniciales?) {
      valoresPorDefecto.value = props.parametrosIniciales.value
    } else {

      const response = await fetch(`/data/${props.modelo.nombre}.json`)
      if (!response.ok) throw new Error('No se pudo cargar el JSON') 
      valoresPorDefecto.value = await response.json()
    }
    parametros.value = crearParametrosIniciales()
  } catch (err) {
    console.error('Error cargando los parámetros por defecto:', err)
  }
})

const simular = async () => {
  detalle.value = null
  cargando.value = true
  try {
    const baseUrl = import.meta.env.VITE_API_URL
    const response = await fetch(`${baseUrl}/simular/${props.modelo.nombre}`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify(parametros.value)
    })

    // Captura los errores 422 (modelo muerto) o 500 que devuelve FastAPI
    if (!response.ok) {
      if (response.status === 422) {
        detalle.value = "Alguna de los parámetros ha matado el modelo, revisalos."
      } else {
        detalle.value = "Se ha producido un error interno en el servidor. Intentalo más tarde."
      }
      return
    }

    const nuevosDatos = await response.json()
    simulacionAnterior.value = simulacionVisible.value
    simulacionActual.value = {
      parametros: { ...parametros.value },
      datos: nuevosDatos
    }
    irAPrevia.value = true

  } catch {
    detalle.value = 'No se ha podido conectar con el servidor.'
  } finally {
    cargando.value = false
  }
}

const cambioParametros = () => {
  if(!simulacionAnterior.value || !simulacionActual.value) return

  irAPrevia.value = !irAPrevia.value
  const destino = irAPrevia.value ? simulacionActual.value : simulacionAnterior.value
  parametros.value = { ...destino.parametros }
  detalle.value = null
}

const restablecer = () => {
  parametros.value = crearParametrosIniciales()
}

function eliminarModelo() {
  emit('quitar-modelo', props.modelo)
}

function sacarModelo() {
  emit('cambiar-pop', props.modelo)
}

function modificarVistaBarra() {
  bocadillo.value?.cerrarInfo()
  vistaBarra.value = !vistaBarra.value
}

// function descargar() {
//   grafica.value?.descargarPng(props.modelo.nombre)
// }

// Genera un CSV con los datos obtenidos
const getCsvDatos = (datos) => {
  const columnas = Object.keys(datos).filter((col) => Array.isArray(datos[col]))
  if (columnas.length === 0) return ''

  const numFilas = datos[columnas[0]].length
  const filas = new Array(numFilas + 1)
  filas[0] = columnas.join(',')

  for (let i = 0; i < numFilas; i++) {
    filas[i + 1] = columnas.map((col) => datos[col][i] ?? '').join(',')
  }

  return filas.join('\n')
}

const descargar = async () => {
  const sim = simulacionVisible.value
  if (!sim || !grafica.value) return
  
  const nombreArchivo = props.modelo.nombre || 'simulacion'
  descargando.value = true

  try {
    const imagenURL = await grafica.value?.obtenerPng()
    if (!imagenURL) return

    const zip = new JSZip()

    // Se guarda la imagen
    const base64 = imagenURL.split(',')[1]
    zip.file(`${nombreArchivo}.png`, base64, { base64: true })

    // Se guardan los parámetros
    zip.file('parametros.json', JSON.stringify(sim.parametros, null, 2))

    // Se genera el CSV con los datos
    const csv = getCsvDatos(sim.datos)
    if (csv) {
      zip.file('datos.csv', csv)
    }

    const zipFile = await zip.generateAsync({type: 'blob', compression: 'DEFLATE'})

    saveAs(zipFile, `${nombreArchivo}.zip`);
    descargando.value = false
  } catch (err) {
    console.error('Error al generar el ZIP:', err)
  } finally {
    descargando.value = false
  }
}


</script>

<template>
  <div class="simulador-container">
    <div class="contenedor-barra">
      <aside v-show="vistaBarra" class="barra-params flex-col">
        <form class="formulario-params" @submit.prevent="simular">
          <div class="cabecera-params">
            <h2 class="titulo-params">Parámetros</h2>
            <button v-if="simulacionAnterior" type="button" class="btn-icono" @click="cambioParametros">
              <span class="material-symbols-outlined">{{ irAPrevia ? 'undo' : 'redo' }}</span>
            </button>
            <button type="button" class="btn-icono" @click="restablecer" :disabled="!cambiosSegunDefecto">
              <span class="material-symbols-outlined">refresh</span>
            </button>
          </div>

          <div class="lista-params flex-col" @scroll="bocadillo?.cerrarInfo()">
            <div v-for="(_, clave) in parametros" :key="clave" class="campo" :class="{
              'cambio-simulado': cambioSimulado(clave),
              'cambio-para-simular': cambioParaSimular(clave)
            }">
              <button type="button" class="btn-icono btn-info"
                @click.stop="bocadillo?.alternarInfo(clave, valoresPorDefecto[clave]?.info, $event)">
                <span class="material-symbols-outlined">info</span>
              </button>
              <label :for="`param-${clave}`" class="campo-nombre">{{ clave }}</label>
              <select v-if="esMultiopcion(clave)" :id="`param-${clave}`" v-model="parametros[clave]" required>
                <option disabled hidden value="">Selecciona...</option>
                <option v-for="opcion in valoresPorDefecto[clave]?.valores" :key="opcion" :value="opcion">{{ opcion }}</option>
              </select>
              <input v-else :id="`param-${clave}`" v-model.number="parametros[clave]" type="number" step="any" required />
            </div>
          </div>

          <button type="submit" class="btn-primario btn-simular" :disabled="cargando || !puedeSimular">{{ cargando ?
            'Simulando...' : 'Simular' }}</button>
        </form>
      </aside>

      <button type="button" class="btn-icono btn-colapsar" @click="modificarVistaBarra">
        <span class="material-symbols-outlined">{{ vistaBarra ? 'chevron_left' : 'chevron_right' }}</span>
      </button>
    </div>

    <section class="zona-graficas flex-col">
      <header class="cabecera-graficas">
        <button type="button" class="btn-icono" :disabled="!simulacionVisible || !!detalle || cargando || descargando"
          @click="descargar">
          <span class="material-symbols-outlined">{{ descargando ? 'pending' : 'download' }}</span>
        </button>
        <button type="button" class="btn-icono" @click="sacarModelo">
          <span class="material-symbols-outlined">{{ props.modelo.flotante ? 'pip_exit' : 'picture_in_picture' }}</span>
        </button>
        <button type="button" class="btn-icono" @click="eliminarModelo">
          <span class="material-symbols-outlined">close</span>
        </button>
      </header>

      <GraficaSimulacion v-if="!cargando && !detalle && simulacionVisible" ref="grafica" :datos="simulacionVisible.datos"
        :titulo="props.modelo.nombre" />
      <div v-else class="placeholder-graficas flex-center">
        <p v-if="cargando">Ejecutando simulación...</p>
        <p v-else-if="detalle" class="texto-error">{{ detalle }}</p>
        <p v-else>Pulsa Simular para generar la gráfica</p>
      </div>
    </section>

    <BocadilloInformacion ref="bocadillo" />
  </div>
</template>

<style scoped>
.simulador-container {
  display: flex;
  width: 100%;
  height: 100%;
  flex: 1;
  box-sizing: border-box;
  border: 1px solid var(--color-borde-oscuro);
  overflow: hidden;
}

.contenedor-barra {
  position: relative;
  display: flex;
  flex-shrink: 0;
}

.barra-params {
  background-color: var(--color-panel);
  width: 235px;
  height: 100%;
  padding: 1rem;
  box-sizing: border-box;
  border-right: 1px solid var(--color-borde-oscuro);
}

.formulario-params {
  display: flex;
  flex-direction: column;
  flex: 1;
  height: 100%;
  min-height: 0;
}

.cabecera-params {
  display: flex;
  justify-content: space-between;
  align-items: center;
  flex-shrink: 0;
}

.titulo-params {
  margin: 0;
  font-size: 1.15rem;
}

.lista-params {
  flex: 1;
  min-height: 0;
  gap: 1rem;
  overflow-y: auto;
  padding-right: 0.6rem;
  margin-bottom: 1rem;
  margin-top: 1rem;
}

.btn-info {
  color: var(--color-primario);
  flex-shrink: 0;
}

/* Campo estandar */
.campo {
  display: flex;
  align-items: center;
  gap: 0.35rem;
  width: 100%;
  font-size: 0.85rem;
}

.campo-nombre {
  flex-shrink: 0;
  width: 56px;
  font-weight: 600;
  overflow: hidden;
  text-overflow: ellipsis;
  white-space: nowrap;
}

.campo input[type='number'],
.campo select {
  flex: 1;
  min-width: 0;
  width: 100%;
  box-sizing: border-box;
  padding: 0.25rem 0.4rem;
  font-size: 0.8rem;
  border: 1px solid var(--color-borde-suave);
  border-radius: 6px;
}

.campo select:invalid {
  color: var(--color-texto-tenue);
}

.campo select option:not(:disabled) {
  color: var(--color-texto);
}

/* Campo simulado */
.campo.cambio-simulado .campo-nombre {
  color: var(--color-primario);
  font-style: italic;
}

.campo.cambio-simulado input[type='number'],
.campo.cambio-simulado select {
  background-color: #ccf9e4;
}

/* Campo para simulado */
.campo.cambio-para-simular .campo-nombre {
  color: #d97706;
  font-style: italic;
}

.campo.cambio-para-simular input[type='number'],
.campo.cambio-para-simular select {
  background-color: #f7ecbc;
}

.btn-simular {
  margin-top: auto;
  flex-shrink: 0;
  align-self: center;
  width: 90%;
  padding: 0.5rem 1.5rem;
}

.btn-colapsar {
  position: absolute;
  left: 100%;
  top: 50%;
  transform: translateY(-50%);
  width: 18px;
  height: 44px;
  padding: 0;
  border-radius: 0 12px 12px 0;
  z-index: var(--z-panel-toggle);
}

.btn-colapsar .material-symbols-outlined {
  font-size: 18px;
  line-height: 1;
}

.zona-graficas {
  flex: 1;
  padding: 1rem 1.25rem;
  box-sizing: border-box;
}

.cabecera-graficas {
  display: flex;
  justify-content: flex-end;
  align-items: center;
  margin-bottom: 0.75rem;
  gap: 10px;
}

.placeholder-graficas {
  flex: 1;
  border: 1px dashed var(--color-borde-suave);
  border-radius: 8px;
  color: var(--color-texto-tenue);
}
</style>