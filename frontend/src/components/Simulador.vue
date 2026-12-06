<script setup>
import { ref } from 'vue'
import GraficaSimulacion from './GraficaSimulacion.vue'
import BocadilloInformacion from './BocadilloInformacion.vue';

const props = defineProps({
  modelo: {
    type: Object,
    required: true
  }
})

// TODO: Sustituir cuando se usen los parámetros por formulario
const valoresPorDefecto = {
  cm: { valorDefecto: 0.007854, info: 'Informacion del parametro' },
  vna: { valorDefecto: 50.0, info: 'Informacion del parametro' },
  vk: { valorDefecto: -77.0, info: 'Informacion del parametro' },
  vl: { valorDefecto: -54.387, info: 'Informacion del parametro' },
  gna: { valorDefecto: 0.94248, info: 'Informacion del parametro' },
  gk: { valorDefecto: 0.282744, info: 'Informacion del parametro' },
  gl: { valorDefecto: 0.0023562, info: 'Informacion del parametro' },
  i_ext: { valorDefecto: 2.5, info: 'Informacion del parametro' }
}

const crearParametrosIniciales = () =>
  Object.fromEntries(
    Object.entries(valoresPorDefecto).map(([clave, config]) => [clave, config.valorDefecto])
  )

const parametros = ref(crearParametrosIniciales())

const emit = defineEmits(['quitar-modelo', 'cambiar-pop'])

const vistaBarra = ref(true)
const datos_simulados = ref(null)
const cargando = ref(false)
const detalle = ref(null)
const grafica = ref(null)
const bocadillo = ref(null)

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
      datos_simulados.value = null
    } else {
      datos_simulados.value = await response.json()
    }
  } catch {
    detalle.value = 'No se ha podido conectar con el servidor.'
    datos_simulados.value = null
  } finally {
    cargando.value = false
  }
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

function descargar() {
  grafica.value?.descargarPng(props.modelo.nombre)
}
</script>

<template>
  <div class="simulador-container">
    <div class="contenedor-barra">
      <aside v-show="vistaBarra" class="barra-params flex-col">
        <form class="formulario-params" @submit.prevent="simular">
          <div class="cabecera-params">
            <h2 class="titulo-params">Parametros</h2>
            <button type="button" class="btn-icono" @click="restablecer">
              <span class="material-symbols-outlined">refresh</span>
            </button>
          </div>
          
          <div class="lista-params flex-col" @scroll="bocadillo?.cerrarInfo()">
            <div v-for="(_, clave) in parametros" :key="clave" class="campo">
              <button type="button" class="btn-icono btn-info" @click.stop="bocadillo?.alternarInfo(clave, valoresPorDefecto[clave]?.info, $event)">
                <span class="material-symbols-outlined">info</span>
              </button>
              <label :for="`param-${clave}`" class="campo-nombre">{{ clave }}</label>
              <input :id="`param-${clave}`" v-model.number="parametros[clave]" type="number" step="any" required />
            </div>
          </div>

            <button type="submit" class="btn-primario btn-simular" :disabled="cargando">{{ cargando ?
          'Simulando...' : 'Simular' }}</button>
        </form>
      </aside>

      <button type="button" class="btn-icono btn-colapsar" @click="modificarVistaBarra">
        <span class="material-symbols-outlined">{{ vistaBarra ? 'chevron_left' : 'chevron_right' }}</span>
      </button>
    </div>

    <section class="zona-graficas flex-col">
      <header class="cabecera-graficas">
        <button type="button" class="btn-icono" :disabled="!datos_simulados" @click="descargar">
          <span class="material-symbols-outlined">download</span>
        </button>
        <button type="button" class="btn-icono" @click="sacarModelo">
          <span class="material-symbols-outlined">{{ props.modelo.flotante ? 'pip_exit' : 'picture_in_picture' }}</span>
        </button>
        <button type="button" class="btn-icono" @click="eliminarModelo">
          <span class="material-symbols-outlined">close</span>
        </button>
      </header>

      <GraficaSimulacion v-if="!cargando && !detalle && datos_simulados" ref="grafica" :datos="datos_simulados"
        :titulo="props.modelo.nombre" />
      <div v-else class="placeholder-graficas flex-center">
        <p v-if="cargando">Ejecutando simulación...</p>
        <p v-else-if="detalle" class="texto-error">{{ detalle }}</p>
        <p v-else>Pulsa Simular para generar la gráfica</p>
      </div>
    </section>

    <BocadilloInformacion ref="bocadillo"/>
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

.campo {
  display: flex;
  align-items: center;
  gap: 0.35rem;
  width: 100%;
  font-size: 0.85rem;
}

.campo-nombre {
  flex-shrink: 0;
  width: 46px;
  font-weight: 600;
}

.campo input[type='number'] {
  flex: 1;
  min-width: 0;
  width: 100%;
  box-sizing: border-box;
  padding: 0.25rem 0.4rem;
  font-size: 0.8rem;
  border: 1px solid var(--color-borde-suave);
  border-radius: 6px;
}

.btn-info {
  color: var(--color-primario);
  flex-shrink: 0;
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