<script setup>
import { ref, watch, onMounted, onUnmounted } from 'vue'
import Plotly from 'plotly.js-dist-min'

const props = defineProps({
  datos: {
    type: Object,
    required: true 
  },
  titulo: {
    type: String,
    default: 'Simulación neuronal'
  }
})

const grafica = ref(null)
let resizeObserver = null

const dibujarGrafica = () => {
  if (!grafica.value || !props.datos?.tiempo?.length) return

  const t = props.datos.tiempo

  const trazas = [
    {
      x: t,
      y: props.datos.v_soma,
      type: 'scattergl',
      mode: 'lines',
      name: 'Vₛ (soma)',
      line: {
        color: '#2563eb',
        width: 1.2
      }
    }
  ]

  const layout = {
    title: {
      text: props.titulo,
      font: { size: 14 }
    },
    xaxis: {
      title: 'Tiempo (ms)',
      range: [0, t[t.length - 1]]
    },
    yaxis: {
      title: 'Vₛ (mV)'
    },
    margin: { t: 45, r: 20, b: 45, l: 55 },
    hovermode: 'x unified'
  }

  const config = {
    responsive: true,
    displaylogo: false,
    modeBarButtonsToRemove: ['lasso2d', 'select2d', 'toImage']
  }

  Plotly.react(grafica.value, trazas, layout, config)
}

const descargarPng = (nombreArchivo = 'simulacion') => {
  if (!grafica.value) return
  Plotly.downloadImage(grafica.value, {
    format: 'png',
    width: 1400,
    height: 600,
    filename: nombreArchivo
  })
}

defineExpose({ descargarPng })

watch(() => [props.datos, props.titulo], dibujarGrafica, { deep: true })

onMounted(() => {
  dibujarGrafica()
  resizeObserver = new ResizeObserver(() => {
    if (grafica.value) Plotly.Plots.resize(grafica.value)
  })
  resizeObserver.observe(grafica.value)
})

onUnmounted(() => {
  resizeObserver?.disconnect()
  if (grafica.value) Plotly.purge(grafica.value)
})
</script>

<template>
  <div ref="grafica" class="lienzo-plotly"></div>
</template>

<style scoped>
.lienzo-plotly {
  width: 100%;
  height: 100%;
  min-height: 260px;
}
</style>