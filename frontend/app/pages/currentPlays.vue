<script setup lang="ts">
import ConsolesDisplay from '~/components/consolesDisplay.vue'

import { useGamesFilter } from '~/composables/gamesFilter.ts'
import { useGames } from '~/data/games.ts'
import { PlayStatus } from '~/types/playStatus.ts'
import FinishModal from '~/components/homePage/finishModal.vue'

const { filteredGames, resetFilter } = useGamesFilter()
const { loadGames } = useGames()

onMounted(async () => {
  resetFilter()
  await loadGames()
})

const currentPlays = computed(() => filteredGames.value.filter((game: Game) => {
  return game.status === PlayStatus.Started
}))

definePageMeta({
  layout: 'main-layout'
})
</script>

<template>
  <div class="w-full h-full">
    <div class="flex flex-col gap-5">
      <p class="font-bold text-2xl text-center">
        Currently Playing
      </p>

      <div class="flex flex-row justify-center">
        <div class="relative w-200">
          <div class="absolute -left-30 top-5 size-30 flex flex-row justify-center">
            <UIcon
              name="i-ui-left-arrow"
              class="size-12 text-primary hover:cursor-pointer hover:-translate-x-3 transition-transform duration-200"
              @click="navigateTo('/')"
            />
          </div>
          <div class="w-200 mask-[linear-gradient(to_bottom,transparent,black_24px,black_calc(100%-20px),transparent)]">
            <div class="min-h-0 max-h-[77vh] flex flex-col gap-5 p-5 overflow-y-auto scrollbar-thin">
              <div
                v-for="game in currentPlays"
              >
                <div class="h-fit w-180 bg-elevated outline-2 outline-neutral-700 rounded-lg p-3">
                  <div class="flex flex-row gap-5">
                    <img
                      :src="game.img"
                      class="aspect-3/4 w-37 rounded-lg hover:scale-105 hover:cursor-pointer transition-all duration-200"
                      @click="navigateTo({ path: '/game', query: { id: game.id } })"
                    >
                    <div class="flex flex-col gap-8">
                      <div>
                        <p
                          class="font-bold pt-1 mb-2 line-clamp-1 hover:scale-105 hover:cursor-pointer"
                          @click="navigateTo({ path: '/game', query: { id: game.id } })"
                        >
                          {{ game.name }}
                        </p>
                        <div class="flex flex-row gap-2">
                          <p
                            v-for="genre in game.genres"
                            class="text-[1vh] outline-1 rounded-lg p-1"
                          >
                            {{ genre }}
                          </p>
                        </div>
                        <ConsolesDisplay
                          :consoles="game.consoles"
                          class="pt-2"
                        />
                      </div>
                      <div class="flex flex-col gap-2">
                        <div>
                          <p>Started: {{ game.start_date }}</p>
                        </div>
                        <FinishModal
                          :game="game"
                          class="w-fit text-sm"
                        />
                      </div>
                    </div>
                  </div>
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>
