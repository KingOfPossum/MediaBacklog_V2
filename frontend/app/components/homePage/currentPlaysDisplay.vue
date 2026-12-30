<script setup lang="ts">
import type { Game } from '~/types/game'
import FinishModal from '~/components/homePage/finishModal.vue'

const props = defineProps<{ game: Game }>()
</script>

<template>
  <div class="bg-accented/40 rounded-lg p-3 flex flex-col gap-3">
    <div
      class="flex flex-row"
    >
      <img
        :src="game.img"
        class="w-24 aspect-3/4 hover:scale-110 hover:cursor-pointer transition-transform duration-200 rounded-lg"
        @click="navigateTo({ path: '/game', query: { id: game.id } })"
      />
      <div class="flex flex-col gap-2 pt-3">
        <p class="px-10 font-bold line-clamp-2">
          {{ game.name }}
        </p>
        <ConsolesDisplay
          :consoles="game.consoles"
          class="px-13 scale-110"
        />
        <div class="pl-10">
          <FinishModal :game="game" />
        </div>
      </div>
    </div>
  </div>
</template>
