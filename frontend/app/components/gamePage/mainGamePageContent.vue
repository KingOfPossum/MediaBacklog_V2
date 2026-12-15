<script setup lang="ts">
const props = defineProps<{ game: Game }>()

const descriptionOpen = ref(false)
const descriptionTooLong = ref(props.game.summary.length > 250)
</script>

<template>
  <div class="h-full flex flex-col gap-5 flex-1 min-w-0">
    <h1 class="underline font-bold text-2xl">
      {{ game.name }}
    </h1>
    <UContainer class="bg-blue-950 rounded-lg outline outline-black p-2 relative">
      <div class="flex flex-col gap-2">
        <h1 class="font-bold uppercase text-center">
          Description
        </h1>
        <p
          :class="descriptionOpen ? 'line-clamp-none' : 'line-clamp-4'"
        >
          {{ game.summary }}
        </p>
      </div>
      <div
        v-if="descriptionTooLong"
        class="flex flex-row justify-center"
      >
        <UButton
          variant="ghost"
          :icon="descriptionOpen ? 'i-lucide-chevron-up' : 'i-lucide-chevron-down'"
          class="relative -bottom-6 text-white"
          @click="descriptionOpen = !descriptionOpen"
        />
      </div>
    </UContainer>
    <div class="flex flex-row justify-between">
      <div>
        <h1 class="font-bold">
          Available on:
        </h1>
        <div>
          <ConsolesDisplay :consoles="game.platforms" />
        </div>
      </div>
      <div>
        <h1 class="font-bold">
          Genres:
        </h1>
        <div class="flex flex-row gap-2">
          <div
            v-for="genre in game.genres"
            class="outline rounded-lg p-1"
          >
            {{ genre }}
          </div>
        </div>
      </div>
    </div>
  </div>
</template>
