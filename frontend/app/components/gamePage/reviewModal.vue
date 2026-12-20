<script setup lang="ts">
const editReviewVal = ref('review.value')
const edit = ref(false)
const open = ref(false)
const maxReviewLength = 400
</script>

<template>
  <UModal
    v-model:open="open"
    title="Review"
    :close="{
      color: 'primary',
      variant: 'outline',
      class: 'rounded-full'
    }"
  >
    <UButton
      label="Show full review"
      class="rounded-full"
      @click="edit=false;"
    />

    <template #body>
      <div class="flex flex-col gap-5">
        <div>
          <UTextarea
            v-model="editReviewVal"
            :rows="10"
            :maxrows="10"
            :maxlength="maxReviewLength"
            :disabled="!edit"
            autoresize
            variant="soft"
            class="w-full"
            :ui="{
              base: 'scrollbar-thin'
            }"
          />
          <p
            v-if="edit"
          >
            {{ editReviewVal.length }} / {{ maxReviewLength }}
          </p>
        </div>
        <div class="w-full">
          <UButton
            v-if="!edit"
            label="Edit"
            color="primary"
            class="flex flex-row justify-start"
            @click="edit=true"
          />
          <UButton
            v-if="edit"
            label="Submit"
            color="secondary"
            class="flex flex-row justify-self-end"
            @click="open = false"
          />
        </div>
      </div>
    </template>
  </UModal>
</template>
