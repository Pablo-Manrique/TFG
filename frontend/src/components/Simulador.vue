<script setup>
import { ref } from 'vue'
const props = defineProps({
  modelo: {
    type: Object,
    required: true
  }
})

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

const emit = defineEmits(['quitar-modelo', 'cambiar-pop'])
</script>

<template>
  <div class="simulador-container">
    <div class="contenedor-barra">
      <aside class="barra-params" v-show="vistaBarra">
        <h2 class="titulo-params">Parametros</h2>
        <ul class="lista-params">
          <li>Parámetro 1</li>
          <li>Parámetro 2</li>
          <li>Parámetro 3</li>
          <li>Parámetro 4</li>
        </ul>
        <button type="button" class="btn-simular">Simular</button>
      </aside>
      <button type="button" class="btn-colapsar" @click="modificarVistaBarra">
        <span class="material-symbols-outlined">{{ vistaBarra ? 'chevron_left' : 'chevron_right' }}</span>
      </button>
    </div>

    <section class="zona-graficas">

      <header class="cabecera-graficas">
        <button type="button" class="btn-accion">
          <span class="material-symbols-outlined">download</span>
        </button>
        <button type="button" class="btn-accion" @click="sacarModelo">
          <span class="material-symbols-outlined">{{ props.modelo.flotante ? 'pip_exit' : 'picture_in_picture' }}</span>
        </button>
        <button type="button" class="btn-accion" @click="eliminarModelo">
          <span class="material-symbols-outlined">close</span>
        </button>
      </header>

    <div class="placeholder-graficas">
        TODO: Aquí se mostrarán las gráficas
      </div>
    </section>
  </div>
</template>

<style scoped>
.simulador-container {
  display: flex;
  width: 100%;
  flex: 1;
  box-sizing: border-box;
  border: 1px solid #000000;
  overflow: hidden;
  height: 100%;
}

.contenedor-barra {
  position: relative;
  display: flex;
}

.barra-params {
  background-color: #c8d1d9;
  width: 220px;
  min-width: 180px;
  height: 100%;
  padding: 1rem;
  box-sizing: border-box;
  display: flex;
  flex-direction: column;
  border-right: 1px solid #000000;
}

.btn-colapsar {
  position: absolute;
  left: 100%;
  top: 50%;
  transform: translateY(-50%);
  width: 18px;
  height: 44px;
  padding: 0;
  background-color: #c8d1d9;
  color: #000000;
  border: none;
  border-radius: 0 12px 12px 0;
  cursor: pointer;
  display: flex;
  align-items: center;
  justify-content: center;
  z-index: 10;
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
  /* Lo mantiene abajo del todo */
  align-self: center;
  /* Lo centra horizontalmente sin afectar a los demás elementos */
  width: 90%;
  /* Se ajusta al texto sin desbordar la barra lateral */
  padding: 0.5rem 1.5rem;
  background-color: #00a65c;
  color: #000000;
  font-weight: 600;
  text-align: center;
  text-decoration: none;
  border: 1px solid #00a65c;
  border-radius: 51px;
  cursor: pointer;
}

.zona-graficas {
  flex: 1;
  padding: 1rem 1.25rem;
  box-sizing: border-box;
  display: flex;
  flex-direction: column;
}

.cabecera-graficas {
  display: flex;
  justify-content: flex-end;
  align-items: center;
  margin-bottom: 0.75rem;
  gap: 10px;
}

.btn-accion {
  background-color: #c8d1d9;
  color: #000000;
  border: none;
  width: 28px;
  height: 28px;
  border-radius: 6px;
  font-weight: bold;
  cursor: pointer;
  display: flex;
  align-items: center;
  justify-content: center;
}

.placeholder-graficas {
  flex: 1;
  display: flex;
  align-items: center;
  justify-content: center;
  border: 1px dashed #cbd5e1;
  border-radius: 8px;
  color: #64748b;
}
</style>