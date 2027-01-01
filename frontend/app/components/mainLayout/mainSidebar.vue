<script setup lang="ts">
import type { NavigationMenuItem } from '@nuxt/ui'

const isSidebarOpen = useState<boolean>('sidebarOpen', () => true)

const toggleSidebar = () => {
  isSidebarOpen.value = !isSidebarOpen.value
}

const items = ref<NavigationMenuItem[]>([
  {
    label: 'Home',
    icon: 'i-ui-home',
    to: '/'
  },
  {
    label: 'Games',
    icon: 'i-ui-games',
    defaultOpen: true,
    children: [
      {
        label: 'Library',
        to: '/gameLibrary'
      },
      {
        label: 'Backlog',
        to: '/gameBacklog'
      }
    ]
  },
  {
    label: 'Books',
    icon: 'i-ui-books',
    defaultOpen: true,
    children: [
      {
        label: 'Library',
        to: '/bookLibrary'
      },
      {
        label: 'Backlog',
        to: '/bookBacklog'
      }
    ]
  }
])
</script>

<template>
  <aside
    :class="[
      'relative shrink-0 h-full transition-all duration-200',
      isSidebarOpen ? 'w-64' : 'w-0 overflow-hidden'
    ]"
  >
    <USidebar
      v-model:open="isSidebarOpen"
      side="left"
      collapsible="offcanvas"
      class="w-64 h-full shadow"
      :ui="{
        gap: 'h-full',
        container:
          'shadow-2xl w-64 top-(--ui-header-height) bottom-0 h-[calc(100%-var(--ui-header-height))]'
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
        isSidebarOpen ? 'left-64' : 'left-0'
      ]"
      @click="toggleSidebar"
    />
  </aside>
</template>
