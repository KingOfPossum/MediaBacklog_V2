<script setup lang="ts">
import GameCard from '~/components/gameView/gameCard.vue'
import { useGames } from '~/data/games.ts'
import { useGamesFilter } from '~/composables/gamesFilter.ts'

const { filteredGames, sortBy } = useGamesFilter()
const { loadGames } = useGames()

onMounted(async () => {
  await loadGames()
  sortBy.value = SortType.DATE
  console.log(filteredGames)
})

definePageMeta({
  layout: 'main-layout'
})
</script>

<template>
  <div class="w-full h-full">
    <div class="w-full text-center">
      <h1 class="text-4xl font-bold">
        Media Backlog
      </h1>
    </div>

    <div class="flex flex-row justify-center">
      <div class="flex flex-col gap-20">
        <div class="flex flex-col gap-2">
          <h2 class="font-bold">Games:</h2>

          <div class="flex flex-row gap-30">
            <div class="flex flex-col gap-2 outline-2 outline-default rounded-lg">
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p class="pl-5 pt-1">Library</p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/gameLibrary')"
                  />
                </div>
                <div
                  class="flex flex-row gap-5 px-5 pt-1 w-fit"
                >
                  <div
                    v-for="i in 5"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
                    />
                  </div>
                </div>
              </div>
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p class="pl-5 pt-1">Backlog</p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/gameBacklog')"
                  />
                </div>

                <div
                  class="flex flex-row gap-5 px-5 py-2 w-fit"
                >
                  <div
                    v-for="i in 5"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
                    />
                  </div>
                </div>
              </div>
            </div>

            <div class="flex flex-col justify-center">
              <div class="outline-2 outline-default rounded-lg w-fit">
                <p class="pl-5">Currently Playing</p>

                <div
                  class="flex flex-row gap-5 px-4 py-2 w-fit"
                >
                  <div
                    v-for="i in 3"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
                    />
                  </div>
                </div>
              </div>
            </div>
          </div>
        </div>

        <div class="flex flex-col gap-2">
          <h2 class="font-bold">Books:</h2>

          <div class="flex flex-row gap-30">
            <div class="flex flex-col gap-2 outline-2 outline-default rounded-lg">
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p class="pl-5 pt-1">Library</p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/bookLibrary')"
                  />
                </div>

                <div
                  class="flex flex-row gap-5 px-5 pt-1 w-fit"
                >
                  <div
                    v-for="i in 5"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
                    />
                  </div>
                </div>
              </div>

              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p class="pl-5 pt-1">Backlog</p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/bookLibrary')"
                  />
                </div>

                <div
                  class="flex flex-row gap-5 px-5 py-2 w-fit"
                >
                  <div
                    v-for="i in 5"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
                    />
                  </div>
                </div>
              </div>
            </div>

            <div class="flex flex-col justify-center">
              <div class="outline-2 outline-default rounded-lg w-fit">
                <p class="pl-5">Currently Reading</p>

                <div
                  class="flex flex-row gap-5 px-5 py-2 w-fit"
                >
                  <div
                    v-for="i in 3"
                    :key="i"
                    class="w-30 aspect-3/4"
                  >
                    <img
                      v-if="filteredGames.length > i"
                      :src="filteredGames[i-1].img"
                      class="w-30 aspect-3/4 hover:scale-110 rounded-lg"
                      @click="navigateTo({ path: '/game', query: { id: filteredGames[i-1].id } })"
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
</template>
