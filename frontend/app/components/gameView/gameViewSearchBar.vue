<script setup lang="ts">
import { searchBar } from '~/composables/searchBar.ts'

const { searchQuery } = searchBar()
</script>

<template>
  <UInput
    v-model="searchQuery"
    icon="andrsrxn:search"
    placeholder="search..."
    class="w-60"
  />
</template>
