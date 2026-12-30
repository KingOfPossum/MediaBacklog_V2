<script setup lang="ts">
import ConsoleFilterPopover from '~/components/gameView/filterComponents/consoleFilterPopover.vue'
import StatusFilterPopover from '~/components/gameView/filterComponents/statusFilterPopover.vue'
import TimeFilterPopover from '~/components/gameView/filterComponents/timeFilterPopover.vue'
import RatingFilterPopover from '~/components/gameView/filterComponents/ratingFilterPopover.vue'

import DateSortButton from '~/components/gameView/sortComponents/dateSortButton.vue'
import RatingSortButton from '~/components/gameView/sortComponents/ratingSortButton.vue'
import TimeSortButton from '~/components/gameView/sortComponents/timeSortButton.vue'
import AddGameModal from "~/components/gameView/addGameModal.vue";
</script>

<template>
  <div class="flex flex-wrap items-center justify-between gap-4 w-full">
    <!--
    <div class="mb-5 flex flex-row gap-5">
      <span class="pt-1">Filter: </span>
      <ConsoleFilterPopover />
      <StatusFilterPopover />
      <TimeFilterPopover />
      <RatingFilterPopover />
    </div>
    -->
    <div class="flex items-center gap-5">
      <UPopover
        arrow
        :content="{
          align: 'start'
        }"
      >
        <UButton
          label="Filter"
          class="rounded-2xl outline-2 outline-black"
        />

        <template #content>
          <div class="flex flex-row gap-5 p-2">
            <ConsoleFilterPopover />
            <StatusFilterPopover />
            <TimeFilterPopover />
            <RatingFilterPopover />
          </div>
        </template>
      </UPopover>

      <UPopover
        arrow
        :content="{
          align: 'start'
        }"
      >
        <UButton
          label="Sort"
          class="rounded-2xl outline-2 outline-black"
        />

        <template #content>
          <div class="flex flex-row gap-5 p-2">
            <DateSortButton />
            <RatingSortButton />
            <TimeSortButton />
          </div>
        </template>
      </UPopover>
    </div>

    <div class="w-30 sm:w-60 md:w-80 lg:w-100 xl:w-120">
      <GameViewSearchBar />
    </div>

    <div>
      <AddGameModal />
    </div>
    <!--
    <div class="mb-5 flex flex-row gap-5">
      <span class="pt-1">Sort: </span>
      <DateSortButton />
      <RatingSortButton />
      <TimeSortButton />
    </div>
    -->
  </div>
</template>
