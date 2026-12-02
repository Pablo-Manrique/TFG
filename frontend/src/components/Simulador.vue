<script setup>
import { ref } from 'vue'
import GraficaSimulacion from './GraficaSimulacion.vue'

const props = defineProps({
  modelo: {
    type: Object,
    required: true
  }
})

// TODO: Sustituir cuando se usen los parámetros por formulario
const parametros = ref({
  cm: 0.007854,
  vna: 50.0,
  vk: -77.0,
  vl: -54.387,
  gna: 0.94248,
  gk: 0.282744,
  gl: 0.0023562,
  i_ext: 2.5
})

const emit = defineEmits(['quitar-modelo', 'cambiar-pop'])

const vistaBarra = ref(true)
const datos_simulados = ref(null)
const cargando = ref(false)
const detalle = ref()
const grafica = ref(null)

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

function eliminarModelo() {
  emit('quitar-modelo', props.modelo)
}

function sacarModelo() {
  emit('cambiar-pop', props.modelo)
}

function modificarVistaBarra() {
  vistaBarra.value = !vistaBarra.value
}

function descargar() {
  grafica.value?.descargarPng(props.modelo.nombre)
}
</script>

<template>
  <div class="simulador-container">
    <div class="contenedor-barra">
      <aside class="barra-params flex-col" v-show="vistaBarra">
        <h2 class="titulo-params">Parametros</h2>
        <ul class="lista-params">
          <li>Parámetro 1</li>
          <li>Parámetro 2</li>
          <li>Parámetro 3</li>
          <li>Parámetro 4</li>
        </ul>
        <button type="button" class="btn-primario btn-simular" :disabled="cargando" @click="simular()">{{ cargando ?
          'Simulando...' : 'Simular' }}</button>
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
}

.barra-params {
  background-color: var(--color-panel);
  width: 220px;
  min-width: 180px;
  height: 100%;
  padding: 1rem;
  box-sizing: border-box;
  border-right: 1px solid var(--color-borde-oscuro);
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

.titulo-params {
  margin: 0 0 0.75rem 0;
  font-size: 1.15rem;
}

.btn-simular {
  margin-top: auto;
  align-self: center;
  width: 90%;
  padding: 0.5rem 1.5rem;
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