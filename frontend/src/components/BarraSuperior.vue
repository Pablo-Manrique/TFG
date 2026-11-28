<script setup>
import { ref } from 'vue';

const isOpen = ref(false);
// Quitamos el '' inicial para que no salga un hueco vacío arriba
const options = ['basic', 'HR-loadparams'];

const emit = defineEmits(['anadir-modelo', 'cambiar-vista']);

function seleccionarModelo(option) {
  isOpen.value = false;
  emit('anadir-modelo', option);
}

function cambiarVista(option) {
  isOpen.value = false;
  emit('cambiar-vista', option);
}
</script>

<template>
  <header class="navbar">
    <img src="/images/logo.png" alt="Logo Neun" class="logo" />
    <nav class="nav-links">
      <button type="button" class="btn-primario nav-button" @click="cambiarVista(true)">Simulaciones</button>

      <div class="dropdown-container">
        <button type="button" class="btn-primario nav-button" @click="isOpen = !isOpen">
          Modelos
        </button>

        <ul v-if="isOpen" class="dropdown-menu">
          <li v-for="option in options" :key="option">
            <button type="button" class="dropdown-item" @click="seleccionarModelo(option)">
              {{ option }}
            </button>
          </li>
        </ul>
      </div>

      <button type="button" class="btn-primario nav-button">Cargar Modelo</button>
      <button type="button" class="btn-primario nav-button" @click="cambiarVista(false)">Tutorial</button>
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

.dropdown-container {
  position: relative;
}

.nav-button {
  position: relative;
  z-index: 2;
  box-sizing: border-box;
  width: 200px;
}

.dropdown-menu {
  position: absolute;
  top: 50%;
  left: 0;
  z-index: 1;
  box-sizing: border-box;
  width: 200px;
  margin: 0;
  padding: 24px 0 8px 0;
  list-style: none;
  background-color: var(--color-dropdown);
  border: 2px solid var(--color-primario-borde);
  border-top: none;
  border-radius: 0 0 22px 22px;
  box-shadow: 0 6px 12px rgba(0, 0, 0, 0.12);
  overflow: hidden;
}

.dropdown-item {
  width: 100%;
  padding: 8px 16px;
  text-align: center;
  font-weight: 500;
  background: none;
  border: none;
  cursor: pointer;
}

.dropdown-item:hover {
  background-color: rgba(0, 166, 92, 0.25);
}
</style>