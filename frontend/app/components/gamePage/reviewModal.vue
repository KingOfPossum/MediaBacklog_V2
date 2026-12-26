<script setup lang="ts">
import { HTTPMethod } from '~/types/httpMethod.ts'

const props = defineProps<{ game: Game }>()

const toast = useToast()

const editReviewVal = ref(props.game.review)
const edit = ref(false)
const open = ref(false)
const maxReviewLength = 400

const onSubmit = async () => {
  const data = {
    id: props.game.id,
    review: editReviewVal.value
  }
  const response = await makeHTTPRequest(HTTPMethod.PATCH, 'library/games/reviews', data)
  if (response.responseCode === HTTPResponseCode.OK) {
    toast.add({
      title: 'Update',
      description: 'Edited review for ' + props.game.name,
      color: 'primary',
      duration: 3000
    })
  } else {
    toast.add({
      title: 'Error',
      description: 'Something went wrong!',
      icon: 'bx:error',
      color: 'error',
      duration: 3000
    })
    if (response.body) {
      console.log(response.body)
    }
  }
  open.value = false
}

const onDelete = async () => {
  const data = {
    id: props.game.id,
    review: ''
  }
  const response = await makeHTTPRequest(HTTPMethod.PATCH, 'library/games/reviews', data)
  if (response.responseCode === HTTPResponseCode.OK) {
    toast.add({
      title: 'Delete',
      description: 'Deleted review for ' + props.game.name,
      color: 'success',
      duration: 3000
    })
  } else {
    toast.add({
      title: 'Error',
      description: 'Something went wrong!',
      icon: 'bx:error',
      color: 'error',
      duration: 3000
    })
    if (response.body) {
      console.log(response.body)
    }
  }
  editReviewVal.value = ''
  open.value = false
}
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
          <div class="relative w-full">
            <p
              v-if="!edit && editReviewVal.length === 0"
              class="absolute text-gray-400 inset-0 flex items-center justify-center w-full pointer-events-none"
            >
              No Review
            </p>
            <UTextarea
              v-model="editReviewVal"
              :rows="10"
              :maxrows="10"
              :maxlength="maxReviewLength"
              :disabled="!edit"
              variant="soft"
              class="w-full"
              :ui="{
                base: 'overflow-y-auto resize-none scrollbar-thin disabled:cursor-default'
              }"
            />
          </div>
          <p
            v-if="edit"
          >
            {{ editReviewVal.length }} / {{ maxReviewLength }}
          </p>
        </div>
        <div class="w-full flex flex-row justify-between">
          <UButton
            v-if="!edit"
            label="Edit"
            color="primary"
            @click="edit=true"
          />
          <UButton
            v-if="!edit"
            label="Delete"
            color="error"
            @click="onDelete()"
          />
          <UButton
            v-if="edit"
            label="Submit"
            color="secondary"
            @click="onSubmit()"
          />
        </div>
      </div>
    </template>
  </UModal>
</template>
