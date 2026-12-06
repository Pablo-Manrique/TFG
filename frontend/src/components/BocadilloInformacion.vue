<script setup>
import { ref, onMounted, onUnmounted } from 'vue'

const infoAbierta = ref(null)

function cerrarInfo() {
	infoAbierta.value = null
}

function alternarInfo(clave, texto, event) {
	if (!event?.currentTarget) return

	if (infoAbierta.value?.clave === clave) {
		cerrarInfo()
		return
	}

	const rect = event.currentTarget.getBoundingClientRect()
	const anchoDialogo = 220
	const altoEstimado = 95

	const left = Math.min(rect.left, window.innerWidth - anchoDialogo - 12)
	const top =
		rect.bottom + altoEstimado > window.innerHeight
			? Math.max(12, rect.top - altoEstimado - 6)
			: rect.bottom + 6

	infoAbierta.value = {
		clave,
		texto: texto || 'Sin información disponible.',
		top,
		left
	}
}

defineExpose({ alternarInfo, cerrarInfo })

onMounted(() => {
	window.addEventListener('click', cerrarInfo)
	window.addEventListener('resize', cerrarInfo)
})

onUnmounted(() => {
	window.removeEventListener('click', cerrarInfo)
	window.removeEventListener('resize', cerrarInfo)
})
</script>

<template>
	<Teleport to="body">
		<div v-if="infoAbierta" class="dialogo-info" :style="{ top: `${infoAbierta.top}px`, left: `${infoAbierta.left}px` }"
			@click.stop>
			<div class="dialogo-info-cabecera">
				<strong>{{ infoAbierta.clave }}</strong>
				<button type="button" class="btn-icono btn-cerrar" @click="cerrarInfo">
					<span class="material-symbols-outlined">close</span>
				</button>
			</div>
			<p class="dialogo-info-texto">{{ infoAbierta.texto }}</p>
		</div>
	</Teleport>
</template>

<style scoped>
.dialogo-info {
	position: fixed;
	z-index: calc(var(--z-ventana) + 100);
	max-width: 500px;
	box-sizing: border-box;
	padding: 0.6rem 0.75rem;
	background-color: var(--color-fondo-blanco);
	border: 1px solid var(--color-borde-oscuro);
	border-radius: 8px;
	font-size: 0.8rem;
	color: var(--color-texto);
}

.dialogo-info-cabecera {
	display: flex;
	justify-content: space-between;
	align-items: center;
	margin-bottom: 0.3rem;
	padding-bottom: 0.25rem;
	border-bottom: 1px solid var(--color-primario-borde);
	color: var(--color-primario);
}

.btn-cerrar {
	color: var(--color-primario);
	width: 17px;
	height: 17px;
}

.btn-cerrar .material-symbols-outlined {
	font-size: 15px;
}

.dialogo-info-texto {
	margin: 0;
	line-height: 1.35;
}
</style>