<script setup>
import { ref } from 'vue';
import BarraSuperior from "./components/BarraSuperior.vue";
import HomeView from "./views/HomeView.vue"
import AboutView from './views/AboutView.vue';

const vista = ref(null)
const simulacion = ref(true)

const manejarAnadirModelo = async (nombreModelo) => {
  vista.value?.anadirModelo(nombreModelo)
  simulacion.value = true
}

const manejarVista = async (sim) => {
  simulacion.value = sim
}
</script>

<template>
  <div class="app-layout flex-col">
    <BarraSuperior @anadir-modelo="manejarAnadirModelo" @cambiar-vista="manejarVista"/>

    <main class="main-content flex-col">
      <HomeView v-show="simulacion" ref="vista" />
      <AboutView v-show="!simulacion" />
    </main>
  </div>
</template>

<style scoped>
.app-layout {
  height: 100vh;
  width: 100%;
}

.main-content {
  flex: 1;
  width: 100%;
  margin: 0 auto;
  box-sizing: border-box;
  overflow-y: auto;
}
</style>
