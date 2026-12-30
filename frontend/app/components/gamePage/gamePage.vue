<script setup lang="ts">
import { useGames } from '~/data/games.ts'
import SideGamePageContent from '~/components/gamePage/sideGamePageContent.vue'
import MainGamePageContent from '~/components/gamePage/mainGamePageContent.vue'

const { games } = useGames()

const isSidebarOpen = useState<boolean>('sidebarOpen', () => true)

const route = useRoute()
const id = computed(() => Number(String(route.query.id ?? '')))

const game = computed(() => {
  const val = games.value.find((g: Game) => g.id === id.value) ?? undefined
  if (val) {
    return val
  } else {
    navigateTo('/')
    return undefined
  }
})
</script>

<template>
  <div class="h-full w-full min-w-0">
    <UContainer
      class="bg-accented/50 outline-2 outline-neutral-700 rounded-lg p-5 flex flex-col gap-5 h-full w-full relative"
    >
      <UIcon
        name="i-ui-left-arrow"
        :class="[
          'absolute top-5 transition-all duration-200 size-12 text-primary hover:-left-25 hover:cursor-pointer',
          isSidebarOpen ? '-left-23' : '-left-20'
        ]"
        @click="navigateTo('/gameLibrary')"
      />
      <div class="flex flex-row flex-1 items-start justify-between">
        <MainGamePageContent
          :game="game"
          class="pr-5"
        />
        <USeparator
          orientation="vertical"
          type="solid"
          size="md"
          color="neutral"
        />
        <SideGamePageContent
          :game="game"
          class="pl-5"
        />
      </div>
    </UContainer>
  </div>
</template>
