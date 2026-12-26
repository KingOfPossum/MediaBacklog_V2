<script setup lang="ts">
import { useGames } from '~/data/games.ts'
import { HTTPMethod } from '~/types/httpMethod.ts'
import { HTTPResponseCode } from '~/types/httpResponseCode.ts'

const { games } = useGames()

const props = defineProps<{ gameId: number }>()
const toast = useToast()

const open = ref(false)

const game = games.value.find((g: Game) => g.id === props.gameId)

const removeGame = async () => {
  const response = await makeHTTPRequest(HTTPMethod.DELETE, 'library/games', { library_id: props.gameId })
  if (response.responseCode === HTTPResponseCode.OK) {
    navigateTo('/')
    toast.add({
      title: 'Success!',
      description: `Successfully removed ${game.name}!`,
      color: 'primary',
      duration: 3000
    })
  } else {
    open.value = false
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
}
</script>

<template>
  <UModal :open="open">
    <UButton
      label="Delete Game"
      color="error"
      icon="i-ui-delete"
      class="rounded-full"
      @click="open=true"
    />

    <template #content>
      <div class="flex flex-col m-5">
        <div class="text-center">
          <h1>
            Do you really want to delete this game?
          </h1>
          <span class="font-bold">{{ game.name ?? 'N/A' }}</span>
        </div>
        <div class="flex flex-row justify-around ">
          <UButton
            icon="at-icons:checkmark"
            color="primary"
            @click="removeGame"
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

<style scoped>

</style>
