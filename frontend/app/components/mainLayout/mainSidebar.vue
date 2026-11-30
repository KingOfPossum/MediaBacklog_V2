<script setup lang="ts">
import type { NavigationMenuItem } from '@nuxt/ui'

const isSidebarOpen = useState<boolean>('sidebarOpen', () => true)

const toggleSidebar = () => {
  isSidebarOpen.value = !isSidebarOpen.value
}

const items = ref<NavigationMenuItem[]>([
  {
    label: 'Home',
    icon: 'i-lucide-home'
  },
  {
    label: 'Games',
    icon: 'i-lucide-gamepad-2',
    defaultOpen: true,
    children: [
      {
        label: 'Library'
      },
      {
        label: 'Backlog'
      }
    ]
  },
  {
    label: 'Books',
    icon: 'i-lucide-book',
    defaultOpen: true,
    children: [
      {
        label: 'Library'
      },
      {
        label: 'Backlog'
      }
    ]
  }
])
</script>

<template>
  <div class="relative">
    <USidebar
      v-model:open="isSidebarOpen"
      side="left"
      collapsible="offcanvas"
      class="w-64"
      :ui="{
        gap: 'h-[calc(100%-var(--ui-header-height))]',
        container:
          'w-64 absolute top-(--ui-header-height) bottom-0 h-[calc(100%-var(--ui-header-height))]'
      }"
    >
      <template #default>
        <UNavigationMenu
          orientation="vertical"
          :items="items"
          :ui="{
            item: 'first:mb-20 mb-10',
            linkLabel: 'text-xl',
            linkLeadingIcon: 'size-6',
            linkTrailingIcon: 'size-6'
          }"
        />
      </template>

      <template #footer>
        <div
          class="flex items-center gap-3"
        >
          <UAvatar
            src="/ProfilePicture.svg"
            size="2xl"
          />
          <span>Profile</span>
        </div>
      </template>
    </USidebar>

    <UButton
      :icon="isSidebarOpen ? 'i-lucide-chevron-left' : 'i-lucide-chevron-right'"
      variant="ghost"
      :class="[
        'fixed top-[calc(50%+var(--ui-header-height)/2)] -translate-y-1/2 z-30 transition-all duration-200 rounded-l-none',
        isSidebarOpen ? 'left-70' : 'left-6'
      ]"
      @click="toggleSidebar"
    />
  </div>
</template>
