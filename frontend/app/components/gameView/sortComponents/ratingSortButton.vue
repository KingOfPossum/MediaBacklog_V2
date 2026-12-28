<script setup lang="ts">
import { useRatingSort } from '~/composables/ratingSort'
import { useGamesFilter } from '~/composables/gamesFilter'
import {SortType} from "~/types/sortType.ts";

const { sortBy } = useGamesFilter()
const { sortRatingAscending } = useRatingSort()

const currentIcon = computed(() => {
  return sortRatingAscending.value ? 'cil:sort-ascending' : 'cil:sort-descending'
})

const toggleAscending = () => {
  if (sortBy.value === SortType.RATING) {
    sortRatingAscending.value = !sortRatingAscending.value
  }
  sortBy.value = SortType.RATING
}
</script>

<template>
  <div>
    <UButton
      label="Rating"
      :icon="currentIcon"
      :color="sortBy === SortType.RATING ? 'primary' : 'secondary'"
      class="hover:cursor-pointer rounded-2xl"
      @click="toggleAscending"
    />
  </div>
</template>
