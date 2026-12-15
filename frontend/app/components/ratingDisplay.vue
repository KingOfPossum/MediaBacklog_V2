<script setup lang="ts">
const props = defineProps<{ rating: number, selectable?: boolean }>()

const emit = defineEmits<{
  (e: 'update:rating', value: number): void
}>()

const hoverRating = ref<number | null>(null)

const getRatingIcon = (gameRating: number, iconNum: number) => {
  const lowerBounds = (iconNum - 1) * 5
  const upperBounds = iconNum * 5

  if (gameRating - 1 < lowerBounds) {
    return '/ratingIcons/star_empty.png'
  }

  if (gameRating - 1 >= upperBounds) {
    return '/ratingIcons/star_full.png'
  }

  switch ((gameRating - 1) % 5) {
    case 1:
      return 'i-ui-star-empty'
    case 2:
      return 'i-ui-star-empty'
    case 3:
      return 'i-ui-star-empty'
    case 4:
      return '/ratingIcons/star_full.png'
    default:
      return '/ratingIcons/star_empty.png'
  }
}

const showSelectedRating = (iconNum: number) => {
  const current = hoverRating.value ?? props.rating
  return getRatingIcon(current, iconNum)
}

const handleStarClick = (i: number) => {
  emit('update:rating', i * 5)
}
</script>

<template>
  <div>
    <div
      v-if="selectable"
      class="flex flex-row gap-0.5"
      @mouseleave="hoverRating=null"
    >
      <img
        v-for="i in 5"
        :key="i"
        :src="showSelectedRating(i)"
        alt=""
        class="hover:scale-120 transition-transform [image-rendering:pixelated]"
        @mouseenter="hoverRating = i * 5"
        @click="handleStarClick(i)"
      >
    </div>
    <div
      v-else
      class="mt-1 flex flex-row gap-0.5"
    >
      <img
        v-for="i in 5"
        :key="i"
        :src="getRatingIcon(rating, i)"
        alt=""
        class="[image-rendering:pixelated]"
      >
    </div>
  </div>
</template>
