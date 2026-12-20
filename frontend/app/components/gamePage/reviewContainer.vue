<script setup lang="ts">
import ReviewModal from '~/components/gamePage/reviewModal.vue'

const review = ref('')
</script>

<template>
  <div class="flex flex-col gap-5">
    <div>
      <h2 class="font-bold">
        Review:
      </h2>
      <UContainer
        class="bg-blue-950 outline-1 outline-black rounded-lg w-full min-h-[5lh] max-h-[5lh]"
      >
        <p
          :class="[
            'whitespace-pre-wrap line-clamp-5 max-w-[30ch] wrap-anywhere',
            review.length > 0 ? '' : 'text-gray-500 text-center justify-center'
          ]"
        >
          {{ review.length > 0 ? review : '\n\nNo review' }}
        </p>
      </UContainer>
    </div>

    <div class="flex flex-row gap-10">
      <ReviewModal />
    </div>
  </div>
</template>
