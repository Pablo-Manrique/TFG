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
      <button type="button" class="nav-button" @click="cambiarVista(true)">Simulaciones</button>

      <div class="dropdown-container">
        <button type="button" class="nav-button" @click="isOpen = !isOpen">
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

      <button type="button" class="nav-button">Cargar Modelo</button>
      <button type="button" class="nav-button" @click="cambiarVista(false)">Tutorial</button>
    </nav>
    <img src="/images/logo.png" alt="Logo Neun" class="logo" />
  </header>
</template>

<style scoped>
.navbar {
  position: relative;
  z-index: 100; /* Mantiene la barra y el desplegable por encima de Simulador */
  display: flex;
  align-items: center;
  justify-content: space-evenly;
  padding: 0.75rem 2rem;
  background-color: #72e7b3;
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
  z-index: 2; /* El botón queda POR ENCIMA del borde superior del menú */
  box-sizing: border-box;
  width: 200px;
  padding: 0.5rem 1rem;
  background-color: #00a65c;
  color: #000000;
  font-weight: 600;
  text-align: center;
  text-decoration: none;
  border-radius: 51px;
  border: 2px solid #007a43;
  cursor: pointer;
}

.dropdown-menu {
  position: absolute;
  top: 50%; /* Nace desde la mitad del botón hacia abajo */
  left: 0;
  z-index: 1; /* Queda POR DEBAJO del botón (z-index: 2) */
  box-sizing: border-box;
  width: 200px; /* Mismo ancho exacto que .nav-button */
  margin: 0;
  padding: 24px 0 8px 0; /* Deja espacio arriba para la mitad tapada por el botón */
  list-style: none;
  background-color: #5cd69f; /* Tono verde integrado con el botón */
  border: 2px solid #007a43;
  border-top: none;
  border-radius: 0 0 22px 22px; /* Recto arriba (oculto) y redondo abajo */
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