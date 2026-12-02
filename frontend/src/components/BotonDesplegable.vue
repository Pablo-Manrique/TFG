<script setup>
import { ref, onMounted, onUnmounted } from 'vue'

defineProps({
  texto: {
    type: String,
    required: true
  },
  opciones: {
    type: Array,
    required: true
  }
})

const emit = defineEmits(['seleccionar'])

const isOpen = ref(false)
const contenedorRef = ref(null)

function elegirOpcion(opcion) {
  isOpen.value = false
  emit('seleccionar', opcion)
}

function cerrarAlHacerClicFuera(event) {
  if (contenedorRef.value && !contenedorRef.value.contains(event.target)) {
    isOpen.value = false
  }
}

onMounted(() => document.addEventListener('click', cerrarAlHacerClicFuera))
onUnmounted(() => document.removeEventListener('click', cerrarAlHacerClicFuera))
</script>

<template>
  <div ref="contenedorRef" class="dropdown-container">
    <button type="button" class="btn-primario dropdown-trigger" @click="isOpen = !isOpen">
      {{ texto }}
    </button>

    <ul v-if="isOpen" class="dropdown-menu">
      <li v-for="opcion in opciones" :key="opcion">
        <button type="button" class="dropdown-item" @click="elegirOpcion(opcion)">
          {{ opcion }}
        </button>
      </li>
    </ul>
  </div>
</template>

<style scoped>
.dropdown-container {
  position: relative;
  width: 200px;
}

.dropdown-trigger {
  position: relative;
  z-index: 2;
  box-sizing: border-box;
  width: 100%;
}

.dropdown-menu {
  position: absolute;
  top: 50%;
  left: 0;
  z-index: 1;
  box-sizing: border-box;
  width: 100%;
  margin: 0;
  padding: 24px 0 8px 0;
  list-style: none;
  background-color: var(--color-dropdown);
  border: 2px solid var(--color-primario-borde);
  border-top: none;
  border-radius: 0 0 22px 22px;
  overflow: hidden;
}

.dropdown-item {
  width: 100%;
  padding: 8px 16px;
  text-align: center;
  font-weight: 500;
  color: var(--color-texto);
  background: none;
  border: none;
  cursor: pointer;
}

.dropdown-item:hover {
  background-color: rgba(0, 166, 92, 0.25);
}
</style>