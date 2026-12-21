<script setup lang="ts">
import GameCard from '~/components/gameView/gameCard.vue'
import AddGameModal from '~/components/gameView/addGameModal.vue'

import { useGamesFilter } from '~/composables/gamesFilter.ts'
import { useGames } from '~/data/games.ts'
import {games} from "~/data/testGames.ts";

const { filteredGames } = useGamesFilter()
const { loadGames } = useGames()

let interval = null

onMounted(async () => {
  await loadGames()

  interval = setInterval(async () => {
    await loadGames()
  }, 10000)
})

/*
onUnmounted(() => {
  if (interval) {
    clearInterval(interval)
  }
})
*/
</script>

<template>
  <UContainer class="w-full h-full min-w-0 flex flex-1 flex-col bg-accented rounded-lg p-5 relative">
    <GameViewHeader />
    <div class="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-3 2xl:grid-cols-4 gap-x-5 gap-y-5 auto-rows-max overflow-y-auto scrollbar-gutter-both scrollbar-thumb-gray-400 flex-1 p-2 pt-5 mt-5 mb-5 mask-[linear-gradient(to_bottom,transparent,black_24px,black_calc(100%-32px),transparent)]">
      <div
        v-for="game in filteredGames"
        :key="game.id"
      >
        <GameCard :game="game" />
      </div>
    </div>
    <div class="absolute bottom-10 right-10">
      <AddGameModal />
    </div>
  </UContainer>
</template>
