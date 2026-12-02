<script setup>
import BotonDesplegable from './BotonDesplegable.vue'

const options = ['basic', 'hodkingHuxleyParams']

const emit = defineEmits(['anadir-modelo', 'cambiar-vista'])

function seleccionarModelo(option) {
  emit('anadir-modelo', option)
}

function cambiarVista(option) {
  emit('cambiar-vista', option)
}
</script>

<template>
  <header class="navbar">
    <img src="/images/logo.png" alt="Logo Neun" class="logo" />
    <nav class="nav-links">
      <button type="button" class="btn-primario nav-button" @click="cambiarVista(true)">
        Simulaciones
      </button>

      <BotonDesplegable texto="Modelos" :opciones="options" @seleccionar="seleccionarModelo" />

      <button type="button" class="btn-primario nav-button">Cargar Modelo</button>
      <button type="button" class="btn-primario nav-button" @click="cambiarVista(false)">
        Tutorial
      </button>
    </nav>
    <img src="/images/logo.png" alt="Logo Neun" class="logo" />
  </header>
</template>

<style scoped>
.navbar {
  position: relative;
  z-index: var(--z-navbar);
  display: flex;
  align-items: center;
  justify-content: space-evenly;
  padding: 0.75rem 2rem;
  background-color: var(--color-navbar);
  box-shadow: 0 2px 4px rgba(0, 0, 0, 0.08);
}

.logo {
  height: 42px;
  width: 42px;
  display: block;
}

.nav-links {
  display: flex;
  align-items: center;
  gap: clamp(1rem, 4vw, 5rem);
}

.nav-button {
  box-sizing: border-box;
  width: 200px;
}
</style>