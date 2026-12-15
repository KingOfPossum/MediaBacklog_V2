<script setup lang="ts">
import { useRatingFilter } from '~/composables/ratingFilter.ts'

const { minRating, maxRating } = useRatingFilter()
</script>

<template>
  <div>
    <UPopover arrow>
      <UButton
        label="Rating"
        class="hover:cursor-pointer rounded-2xl"
      />

      <template #content>
        <div class="w-53 p-1 pt-2">
          <div class="flex flex-row items-center gap-2">
            <RatingDisplay
              v-model:rating="minRating"
              :selectable="true"
            />
            <div>-</div>
            <RatingDisplay
              v-model:rating="maxRating"
              :selectable="true"
            />
          </div>
        </div>
      </template>
    </UPopover>
  </div>
</template>
