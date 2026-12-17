<script setup lang="ts">
import GameWindow from '~/components/404Page/duckGame/gameWindow.vue'
</script>

<template>
  <div class="max-w-2xl mx-auto py-16 px-4 text-center space-y-30">
    <div class="space-y-4">
      <p class="text-xl font-semibold uppercase tracking-wide text-primary">
        404
      </p>
      <h1 class="text-3xl font-bold">
        Page Not Found
      </h1>
    </div>
    <GameWindow />
    <div class="flex flex-row justify-center">
      <button
        class="inline-flex items-center justify-center"
        @click="navigateTo('/')"
      >
        <img
          src="/duckGame/back_button.png"
          alt="Back To Home"
          class="size-48 [image-rendering:pixelated] hover:opacity-75 active:opacity-50"
        >
      </button>
    </div>
  </div>
</template>
