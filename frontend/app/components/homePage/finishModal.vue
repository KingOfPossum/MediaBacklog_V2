<script setup lang="ts">
import {HTTPMethod} from "~/types/httpMethod.ts";

const props = defineProps<{ game: Game }>()
const toast = useToast()

const open = ref(false)

const onSubmit = async () => {
  const data = {
    id: props.game.id,
    status: PlayStatus[PlayStatus.Completed],
    rating: -1
  }

  const response = await makeHTTPRequest(HTTPMethod.PATCH, 'library/games', data)

  if (response.responseCode === HTTPResponseCode.OK) {
    toast.add({
      title: 'Success',
      description: `Marked ${props.game.name} as Completed!`,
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
</script>

<template>
  <UModal :open="open">
    <UButton
      icon="i-ui-edit"
      label="Mark as finished"
      size="sm"
      @click="open=true"
    />

    <template #content>
      <div class="flex flex-col m-5">
        <div class="text-center">
          <h1>
            Do you want to mark this game as Completed?
          </h1>
          <span class="font-bold">{{ game.name ?? 'N/A' }}</span>
        </div>
        <div class="flex flex-row justify-around ">
          <UButton
            icon="at-icons:checkmark"
            color="primary"
            @click="onSubmit"
          />
          <UButton
            icon="akar-icons:cross"
            color="error"
            @click="open=false"
          />
        </div>
      </div>
    </template>
  </UModal>
</template>
