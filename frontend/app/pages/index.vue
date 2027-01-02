<script setup lang="ts">
import { useGames } from '~/data/games.ts'
import { useGamesFilter } from '~/composables/gamesFilter.ts'
import { PlayStatus } from "~/types/playStatus.ts";
import CurrentPlaysDisplay from "~/components/homePage/currentPlaysDisplay.vue";

const { filteredGames, sortBy, resetFilter } = useGamesFilter()
const { loadGames } = useGames()

onMounted(async () => {
  sortBy.value = SortType.DATE
  resetFilter()
  await loadGames()
})

const latestGames = computed(() => filteredGames.value.slice(0, 4))
const currentPlays = computed(() => filteredGames.value.filter((game: Game) => {
  return game.status === PlayStatus.Started
}))

const modal_open = ref(false)

definePageMeta({
  layout: 'main-layout'
})
</script>

<template>
  <div class="w-full h-full flex flex-col gap-15">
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
            <div class="flex flex-col outline-2 outline-default bg-elevated/40 rounded-lg">
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 pt-1 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/gameLibrary')"
                  >
                    Library
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/gameLibrary')"
                  />
                </div>

                <div class="px-5 w-180 h-40">
                  <div
                    v-if="latestGames.length > 0"
                    class="flex flex-row gap-5 w-fit"
                  >
                    <div
                      v-for="i in 5"
                      :key="i"
                      class="w-30 aspect-3/4"
                    >
                      <div
                        v-if="filteredGames.length > 0 && i === latestGames.length + 1"
                        class="w-full h-full rounded-lg bg-elevated/80 flex flex-col justify-center hover:scale-105 hover:cursor-pointer transition-transform duration-200"
                        @click="navigateTo('/gameLibrary')"
                      >
                        <p class="text-lg text-muted text-center">
                          {{ filteredGames.length - latestGames.length }}+
                        </p>
                      </div>
                      <div v-else>
                        <img
                          v-if="latestGames.length >= i"
                          :src="latestGames[i-1].img"
                          class="w-30 aspect-3/4 hover:scale-105 hover:cursor-pointer transition-transform duration-200 rounded-lg"
                          @click="navigateTo({ path: '/game', query: { id: latestGames[i-1].id } })"
                        />
                      </div>
                    </div>
                  </div>

                  <div
                    v-else
                    class="h-full flex flex-col justify-center pb-5"
                  >
                    <p class="text-center text-gray-500">
                      Nothing to show
                    </p>
                  </div>
                </div>
              </div>

              <USeparator
                size="sm"
                class="my-3 px-3"
              />

              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 pt-1 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/gameBacklog')"
                  >
                    Backlog
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/gameBacklog')"
                  />
                </div>

                <div class="px-5 w-180 h-40">
                  <div
                    v-if="false"
                    class="flex flex-row gap-5 w-fit"
                  >
                    <div
                      v-for="i in 5"
                      :key="i"
                      class="w-30 aspect-3/4"
                    >
                      <!-- TODO need to implement backlog -->
                    </div>
                  </div>

                  <div
                    v-else
                    class="h-full flex flex-col justify-center pb-5"
                  >
                    <p class="text-center text-gray-500">
                      Nothing to show
                    </p>
                  </div>
                </div>
              </div>
            </div>

            <div class="flex flex-col justify-center">
              <div class="outline-2 outline-default bg-elevated/40 rounded-lg w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 pt-1 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/currentPlays')"
                  >
                    Currently Playing
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/currentPlays')"
                  />
                </div>

                <div
                  v-if="currentPlays.length > 0"
                  class="flex flex-col gap-5 px-4 pt-2 pb-6 w-fit"
                >
                  <div
                    v-for="i in 2"
                    :key="i"
                    class="w-110 h-40"
                  >
                    <CurrentPlaysDisplay
                      v-if="currentPlays && currentPlays[i-1] && currentPlays.length >= i"
                      :game="currentPlays[i-1]"
                    />
                  </div>

                  <div v-if="currentPlays.length > 2">
                    <USeparator size="sm"/>
                    <p
                      class="text-center text-muted py-2 hover:scale-110 hover:cursor-pointer transition-all duration-200"
                      @click="navigateTo('/currentPlays')"
                    >
                      {{ currentPlays.length - 2 }}+
                    </p>
                  </div>
                </div>

                <div
                  v-else
                  class="w-110 h-78 flex flex-col justify-center"
                >
                  <p class="pb-10 text-center text-gray-500">
                    Nothing to show
                  </p>
                </div>
              </div>
            </div>
          </div>
        </div>

        <div class="flex flex-col gap-2">
          <h2 class="font-bold">Books:</h2>

          <div class="flex flex-row gap-30">
            <div class="flex flex-col outline-2 outline-default bg-elevated/40 rounded-lg">
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 pt-1 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/bookLibrary')"
                  >
                    Library
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/bookLibrary')"
                  />
                </div>

                <div class="px-5 py-2 w-180 h-40">
                  <div
                    v-if="false"
                    class="flex flex-row gap-5 w-fit"
                  >
                    <div
                      v-for="i in 5"
                      :key="i"
                      class="w-30 aspect-3/4"
                    >
                      <!-- TODO need books to show -->
                    </div>
                  </div>

                  <div
                    v-else
                    class="h-full flex flex-col justify-center pb-5"
                  >
                    <p class="text-center text-gray-500">
                      Nothing to show
                    </p>
                  </div>
                </div>
              </div>
              <USeparator
                size="sm"
                class="my-3 px-3"
              />
              <div class="w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/bookBacklog')"
                  >
                    Backlog
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/bookBacklog')"
                  />
                </div>

                <div class="px-5 py-2 w-180 h-40">
                  <div
                    v-if="false"
                    class="flex flex-row gap-5 w-fit"
                  >
                    <div
                      v-for="i in 5"
                      :key="i"
                      class="w-30 aspect-3/4"
                    >
                      <!-- TODO need books to show -->
                    </div>
                  </div>

                  <div
                    v-else
                    class="h-full flex flex-col justify-center pb-10"
                  >
                    <p class="text-center text-gray-500">
                      Nothing to show
                    </p>
                  </div>
                </div>
              </div>
            </div>

            <div class="flex flex-col justify-center">
              <div class="outline-2 outline-default bg-elevated/40 rounded-lg w-fit">
                <div class="flex flex-row justify-between">
                  <p
                    class="pl-5 pt-1 hover:scale-105 hover:cursor-pointer"
                    @click="navigateTo('/currentReads')"
                  >
                    Currently Reading
                  </p>
                  <UIcon
                    name="i-ui-right-arrow"
                    class="mr-5 hover:mr-3 hover:cursor-pointer text-primary size-8 transition-all duration-200"
                    @click="navigateTo('/currentReads')"
                  />
                </div>

                <div
                  v-if="false"
                  class="flex flex-col gap-6 px-4 py-2 w-fit"
                >
                  <div
                    v-for="i in 2"
                    :key="i"
                    class="w-110 h-36"
                  >
                    <!-- TODO need books to show -->
                  </div>
                </div>

                <div
                  v-else
                  class="w-110 h-78 flex flex-col justify-center"
                >
                  <p class="pb-10 text-center text-gray-500">
                    Nothing to show
                  </p>
                </div>
              </div>
            </div>
          </div>
        </div>
      </div>
    </div>
  </div>
</template>
