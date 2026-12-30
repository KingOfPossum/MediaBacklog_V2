<script setup lang="ts">
import { useTimeSort } from '~/composables/timeSort.ts'
import { useGamesFilter } from "~/composables/gamesFilter.ts";
import {SortType} from "~/types/sortType.ts";

const { sortBy } = useGamesFilter()
const { sortTimeAscending } = useTimeSort()

const currentIcon = computed(() => {
  return sortTimeAscending.value ? 'cil:sort-ascending' : 'cil:sort-descending'
})

const toggleAscending = () => {
  if (sortBy.value === SortType.TIME) {
    sortTimeAscending.value = !sortTimeAscending.value
  }
  sortBy.value = SortType.TIME
}
</script>

<template>
  <div>
    <UButton
      label="Duration"
      :icon="currentIcon"
      :color="sortBy === SortType.TIME ? 'primary' : 'secondary'"
      class="hover:cursor-pointer rounded-2xl "
      @click="toggleAscending"
    />
  </div>
</template>
