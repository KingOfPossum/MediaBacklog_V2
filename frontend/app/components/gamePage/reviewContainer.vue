<script setup lang="ts">
import ReviewModal from '~/components/gamePage/reviewModal.vue'

const props = defineProps<{ game: Game }>()
</script>

<template>
  <div class="flex flex-col gap-5">
    <div class="flex flex-col gap-2">
      <h2 class="font-bold">
        Review:
      </h2>
      <UContainer
        class="bg-blue-950 outline-1 outline-black rounded-lg w-full min-h-[6lh] max-h-[6lh]"
      >
        <p
          :class="[
            'whitespace-pre-wrap line-clamp-5 min-w-[25ch] max-w-[25ch] wrap-anywhere py-3',
            game.review.length > 0 ? '' : 'text-gray-500 text-center justify-center'
          ]"
        >
          {{ game.review.length > 0 ? game.review : '\n\nNo review' }}
        </p>
      </UContainer>
    </div>

    <div class="flex flex-row gap-10">
      <ReviewModal :game="game" />
    </div>
  </div>
</template>
