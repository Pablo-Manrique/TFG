<script setup>
import { ref } from 'vue'

const props = defineProps({
  modelo: {
    type: Object,
    required: true
  }
})

const emit = defineEmits(['quitar-modelo', 'cambiar-pop'])

const vistaBarra = ref(true)

function eliminarModelo() {
  emit('quitar-modelo', props.modelo)
}

function sacarModelo() {
  emit('cambiar-pop', props.modelo)
}

function modificarVistaBarra() {
  vistaBarra.value = !vistaBarra.value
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
        <button type="button" class="btn-primario btn-simular">Simular</button>
      </aside>
      <button type="button" class="btn-icono btn-colapsar" @click="modificarVistaBarra">
        <span class="material-symbols-outlined">{{ vistaBarra ? 'chevron_left' : 'chevron_right' }}</span>
      </button>
    </div>

    <section class="zona-graficas flex-col">
      <header class="cabecera-graficas">
        <button type="button" class="btn-icono">
          <span class="material-symbols-outlined">download</span>
        </button>
        <button type="button" class="btn-icono" @click="sacarModelo">
          <span class="material-symbols-outlined">{{ props.modelo.flotante ? 'pip_exit' : 'picture_in_picture' }}</span>
        </button>
        <button type="button" class="btn-icono" @click="eliminarModelo">
          <span class="material-symbols-outlined">close</span>
        </button>
      </header>

      <div class="placeholder-graficas flex-center">
        TODO: Aquí se mostrarán las gráficas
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