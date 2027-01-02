<script setup lang="ts">
import { useConsoleFilter } from '~/composables/consoleFilter.ts'
import { getStatusNames } from '~/types/playStatus.ts'
import { useGamesFilter } from '~/composables/gamesFilter.ts'
import { useDateSort } from '~/composables/dateSort.ts'
import { HTTPMethod } from '~/types/httpMethod.ts'
import { HTTPResponseCode } from '~/types/httpResponseCode.ts'
import { CalendarDate } from '@internationalized/date'

const { consoles } = useConsoleFilter()
const { sortBy } = useGamesFilter()
const { sortDateAscending } = useDateSort()

const toast = useToast()

const nameValue = ref('')
const platformValue = ref('')
const statusValue = ref('')
const gameRating = ref(1)
const previewImage = ref('/images/placeholder.jpg')

const date = new Date()
const year = date.getFullYear()
const month = date.getMonth() + 1
const day = date.getDate()

const currentDate = new CalendarDate(year, month, day)
const startDateValue = ref(new CalendarDate(year, month, day))
const finishedDateValue = ref(new CalendarDate(year, month, day))

let timeoutID = -1

const open = ref(false)

const resetFields = () => {
  nameValue.value = ''
  platformValue.value = ''
  statusValue.value = ''
  gameRating.value = 1
  previewImage.value = '/images/placeholder.jpg'
  startDateValue.value = new CalendarDate(year, month, day)
  finishedDateValue.value = new CalendarDate(year, month, day)
}

const onSubmit = async () => {
  if (nameValue.value === '' || platformValue.value === '' || statusValue.value === '') {
    toast.add({
      title: 'Error',
      description: 'Need to fill in all required fields',
      icon: 'bx:error',
      color: 'error',
      duration: 3000
    })
  } else {
    const data = {
      game: nameValue.value,
      platform: platformValue.value,
      status: statusValue.value,
      rating: statusValue.value === PlayStatus[PlayStatus.Completed] ? gameRating.value : -1,
      date: currentDate.toString(),
      start_date: (statusValue.value === PlayStatus[PlayStatus.Started] || statusValue.value === PlayStatus[PlayStatus.Completed]) ? startDateValue.value.toString() : 'NULL',
      finish_date: statusValue.value === PlayStatus[PlayStatus.Completed] ? finishedDateValue.value.toString() : 'NULL'
    }
    const response: HTTPResponse = await makeHTTPRequest(HTTPMethod.POST, 'library/games', data)

    if (response.responseCode !== HTTPResponseCode.OK) {
      console.error(`${HTTPResponseCode[response.responseCode]} : ${response.body ? response.body : ''}`)
      toast.add({
        title: 'Error',
        description: 'Something went wrong',
        icon: 'bx:error',
        color: 'error',
        duration: 3000
      })
    } else {
      toast.add({
        title: 'Success',
        description: 'Successfully added ' + nameValue.value,
        color: 'primary',
        duration: 3000
      })
    }

    open.value = false
    sortBy.value = SortType.DATE
    sortDateAscending.value = false
  }
}

const fetchPreview = async () => {
  let params

  if (platformValue.value !== '') {
    params = {
      name: nameValue.value,
      platform: platformValue.value
    }
  } else {
    params = {
      name: nameValue.value
    }
  }

  const response = await makeHTTPGETRequest('igdb', params)

  if (response.responseCode !== HTTPResponseCode.OK || !response.body) {
    previewImage.value = '/images/placeholder.jpg'
    return
  }

  if (nameValue.value !== '' && response.body['igdb_id'] !== -1 && response.body['cover_url'] != '(null)') {
    previewImage.value = response.body['cover_url']
  } else {
    previewImage.value = '/images/placeholder.jpg'
  }
}

const checkForEndOfInput = () => {
  if (timeoutID !== -1) {
    clearTimeout(timeoutID)
  }
  timeoutID = setTimeout(async () => {
    await fetchPreview()
  }, 500)
}
</script>

<template>
  <UModal
    v-model:open="open"
    title="Add Game"
    :transition="true"
    :close="{
      color: 'primary',
      variant: 'outline',
      class: 'rounded-full'
    }"
  >
    <UButton
      label="+ Add"
      color="secondary"
      class="hover:cursor-pointer px-4 rounded-2xl font-bold outline-black outline-2"
      @click="resetFields"
    />

    <template #body>
      <UForm
        @submit="onSubmit"
      >
        <div class="flex flex-row gap-5">
          <div class="flex flex-col gap-3 pl-5">
            <UFormField
              label="Name"
              required
            >
              <UInput
                v-model="nameValue"
                class="w-50"
                placeholder="Enter name"
                @keydown="checkForEndOfInput"
              />
            </UFormField>

            <UFormField
              label="Platform"
              required
            >
              <USelectMenu
                v-model="platformValue"
                :items="consoles"
                placeholder="Select Platform"
                class="w-50"
                @change="() => {
                  if (nameValue !== '') {
                    fetchPreview()
                  }
                }"
              />
            </UFormField>

            <UFormField
              label="Status"
              required
            >
              <USelectMenu
                v-model="statusValue"
                :items="getStatusNames()"
                placeholder="Select Status"
                class="w-50"
              />
            </UFormField>

            <div class="h-8">
              <UFormField
                v-if="statusValue === PlayStatus[PlayStatus.Completed]"
                label="Rating"
              >
                <RatingDisplay
                  v-model:rating="gameRating"
                  :selectable="true"
                />
              </UFormField>
            </div>

            <div class="absolute top-72 right-10">
              <UButton
                type="submit"
                label="Add"
                color="secondary"
                class="hover:cursor-pointer"
              />
            </div>
          </div>

          <div class="pl-5 pr-5 pt-2 pb-2 shrink-0">
            <img
              id="addGameImage"
              :src="previewImage"
              class="rounded-lg h-60 aspect-3/4 object-cover"
              @click="console.log(startDateValue.toString())"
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
