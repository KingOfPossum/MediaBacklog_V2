<script setup lang="ts">
import {getStatusNames, PlayStatus} from '~/types/playStatus.ts'
import {HTTPMethod} from '~/types/httpMethod.ts'
import {CalendarDate} from "@internationalized/date";

const props = defineProps<{ game: Game }>()
const toast = useToast()

const open = ref(false)

const statusValue = ref(PlayStatus[props.game.status])
const ratingValue = ref(props.game.rating)

const date = new Date()
const year = date.getFullYear()
const month = date.getMonth() + 1
const day = date.getDate()

const currentDate = new CalendarDate(year, month, day)
const startDateValue = ref(new CalendarDate(year, month, day))
const finishedDateValue = ref(new CalendarDate(year, month, day))

onMounted(() => {
  console.log(props.game)
  if (props.game.start_date && props.game.start_date !== 'NULL' && (props.game.status === PlayStatus.Started || props.game.status === PlayStatus.Completed)) {
    const split_date = props.game.start_date.split('-')
    startDateValue.value = new CalendarDate(Number(split_date[0]), Number(split_date[1]), Number(split_date[2]))
  }

  if (props.game.finish_date && props.game.finish_date !== 'NULL' && props.game.status === PlayStatus.Completed) {
    const split_date = props.game.finish_date.split('-')
    finishedDateValue.value = new CalendarDate(Number(split_date[0]), Number(split_date[1]), Number(split_date[2]))
  }
})

const onSubmit = async () => {
  const data = {
    id: props.game.id,
    status: statusValue.value,
    rating: statusValue.value === PlayStatus[PlayStatus.Completed] ? ratingValue.value : 0,
    start_date: (statusValue.value === PlayStatus[PlayStatus.Started] || statusValue.value === PlayStatus[PlayStatus.Completed]) ? startDateValue.value.toString() : 'NULL',
    finish_date: statusValue.value === PlayStatus[PlayStatus.Completed] ? finishedDateValue.value.toString() : 'NULL'
  }
  const response = await makeHTTPRequest(HTTPMethod.PATCH, 'library/games', data)
  open.value = false
  if (response.responseCode === HTTPResponseCode.OK) {
    toast.add({
      title: 'Success',
      description: 'Successfully updated game',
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
}
</script>

<template>
  <UModal
    v-model:open="open"
    title="Edit Game"
    :transition="true"
    :close="{
      color: 'primary',
      variant: 'outline',
      class: 'rounded-full'
    }"
  >
    <UButton
      label="Edit entry"
      icon="i-ui-edit"
      class="rounded-full"
    />

    <template #body>
      <UForm
        @submit="onSubmit"
      >
        <div class="flex flex-row gap-5">
          <div class="flex flex-col gap-3 pl-5">
            <UFormField
              label="Name"
            >
              <UInput
                :default-value="props.game.name"
                class="w-50"
                disabled
              />
            </UFormField>

            <UFormField
              label="Platform"
            >
              <USelectMenu
                :default-value="props.game.consoles[0]"
                class="w-50"
                disabled
              />
            </UFormField>

            <UFormField
              label="Status"
            >
              <USelectMenu
                v-model="statusValue"
                :items="getStatusNames()"
                class="w-50"
              />
            </UFormField>

            <div class="h-8">
              <UFormField
                v-if="statusValue === PlayStatus[PlayStatus.Completed]"
                label="Rating"
              >
                <RatingDisplay
                  v-model:rating="ratingValue"
                  :selectable="true"
                />
              </UFormField>
            </div>

            <div class="absolute top-72 right-10">
              <UButton
                type="submit"
                label="Update"
                color="secondary"
                class="hover:cursor-pointer"
              />
            </div>
          </div>

          <div class="pl-5 pr-5 pt-2 pb-2 shrink-0">
            <img
              id="addGameImage"
              :src="props.game.img"
              class="rounded-lg h-60 aspect-3/4 object-cover"
            >
          </div>
        </div>

        <div class="flex flex-row justify-around">
          <UFormField
            label="Started"
            :required="statusValue === PlayStatus[PlayStatus.Started] || statusValue === PlayStatus[PlayStatus.Completed]"
          >
            <UInputDate
              v-model="startDateValue"
              :max-value="currentDate"
              class="w-50 h-8 rounded-lg"
              :disabled="statusValue !== PlayStatus[PlayStatus.Started] && statusValue !== PlayStatus[PlayStatus.Completed]"
            >
              <template #leading>
                <UPopover class="rounded-3xl">
                  <UButton
                    icon="i-lucide-calendar"
                    variant="link"
                    size="sm"
                    class="px-0"
                    :disabled="statusValue !== PlayStatus[PlayStatus.Started] && statusValue !== PlayStatus[PlayStatus.Completed]"
                  />

                  <template #content>
                    <UCalendar
                      v-model="startDateValue"
                      class="p-2"
                    />
                  </template>
                </UPopover>
              </template>
            </UInputDate>
          </UFormField>

          <UFormField
            label="Finished"
            :required="statusValue === PlayStatus[PlayStatus.Completed]"
          >
            <UInputDate
              v-model="finishedDateValue"
              :max-value="currentDate"
              icon="i-lucide-calendar"
              class="w-50 h-8 rounded-lg"
              :disabled="statusValue !== PlayStatus[PlayStatus.Completed]"
            >
              <template #leading>
                <UPopover class="rounded-3xl">
                  <UButton
                    icon="i-lucide-calendar"
                    variant="link"
                    size="sm"
                    class="px-0"
                    :disabled="statusValue !== PlayStatus[PlayStatus.Completed]"
                  />

                  <template #content>
                    <UCalendar
                      v-model="finishedDateValue"
                      class="p-2"
                    />
                  </template>
                </UPopover>
              </template>
            </UInputDate>
          </UFormField>
        </div>
      </UForm>
    </template>
  </UModal>
</template>
