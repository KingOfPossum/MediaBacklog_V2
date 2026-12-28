<script setup lang="ts">
import { useGamesFilter } from '~/composables/gamesFilter.ts'
import { useDateSort } from '~/composables/dateSort.ts'
import {SortType} from "~/types/sortType.ts";

const { sortBy } = useGamesFilter()
const { sortDateAscending } = useDateSort()

const currentIcon = computed(() => {
  return sortDateAscending.value ? 'cil:sort-ascending' : 'cil:sort-descending'
})

const toggleAscending = () => {
  if (sortBy.value === SortType.DATE) {
    sortDateAscending.value = !sortDateAscending.value
  }
  sortBy.value = SortType.DATE
}
</script>

<template>
  <div>
    <UButton
      label="Date"
      :icon="currentIcon"
      :color="sortBy === SortType.DATE ? 'primary' : 'secondary'"
      class="hover:cursor-pointer rounded-2xl"
      @click="toggleAscending"
    />
  </div>
</template>
