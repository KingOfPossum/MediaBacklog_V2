<script setup lang="ts">
import { searchBar } from '~/composables/searchBar.ts'

const { searchQuery } = searchBar()
</script>

<template>
  <UInput
    v-model="searchQuery"
    icon="i-ui-search"
    placeholder="search..."
  />
</template>
