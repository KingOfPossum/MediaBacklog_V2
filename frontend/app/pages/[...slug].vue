<script setup lang="ts">

import GameWindow from "~/components/404Page/duckGame/gameWindow.vue";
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
      <UButton
        label="Back to Home"
        class="w-80 h-20 inline-flex items-center justify-center text-2xl"
        @click="navigateTo('/')"
      />
    </div>
  </div>
</template>
