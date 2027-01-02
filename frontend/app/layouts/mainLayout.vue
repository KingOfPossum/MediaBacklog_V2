<script setup lang="ts">
import MainSidebar from '~/components/mainLayout/mainSidebar.vue'
import MainHeader from '~/components/mainLayout/mainHeader.vue'
</script>

<template>
  <div class="flex flex-col h-screen overflow-hidden">
    <MainHeader class="shadow-2xl" />
    <div class="flex flex-1 min-w-0 px-20 py-10 overflow-hidden">
      <MainSidebar />
      <slot class="flex-1 min-w-0 h-full" />
    </div>
  </div>
</template>
