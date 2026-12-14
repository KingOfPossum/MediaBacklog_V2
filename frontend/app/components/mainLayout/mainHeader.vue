<script setup lang="ts">
import { searchBar } from '~/composables/searchBar.ts'

const iconSrc = ref('/ProfilePicture.svg')

const normalSrc = '/ProfilePicture.svg'
const hoverSrc = '/ProfilePictureHover.svg'
</script>

<template>
  <UHeader
    :toggle="false"
    :ui="{
      container: 'max-w-none px-4 sm:px-6'
    }"
  >
    <template #title>
      <div class="flex items-center gap-3">
        <img
          :src="iconSrc"
          class="w-20 h-20"
          @mouseenter="iconSrc = hoverSrc"
          @mouseleave="iconSrc = normalSrc"
        />
        <span>Media Backlog</span>
      </div>
    </template>
  </UHeader>
</template>
