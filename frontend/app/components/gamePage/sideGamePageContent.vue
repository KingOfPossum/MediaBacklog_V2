<script setup lang="ts">
import UpdateGameModal from '~/components/gamePage/updateGameModal.vue'
import DeleteGameModal from '~/components/gamePage/deleteGameModal.vue'
import TimesToBeatDisplay from '~/components/gamePage/timesToBeatDisplay.vue'
import GameUserInfo from '~/components/gamePage/gameUserInfo.vue'
import MetacritcScoreDisplay from "~/components/gamePage/metacritcScoreDisplay.vue";

const props = defineProps<{ game: Game }>()

const review = ref('')
const editReviewVal = ref(review.value)
const edit = ref(false)
const open = ref(false)
const maxReviewLength = 400
</script>

<template>
  <div class="h-full flex flex-col gap-8 justify-between">
    <div class="flex flex-col gap-8">
      <div class="rounded-2xl flex h-72 items-center justify-center overflow-hidden p-2 mx-8">
        <img
          :src="game.img ?? '/placeholder.png'"
          :alt="game.name"
          class="h-full object-cover aspect-3/4 rounded-lg shadow-md"
          @error="() => { this.src='/images/placeholder.jpg' }"
        />
      </div>
      <div class="flex flex-col gap-10">
        <GameUserInfo :game="game" />
        <div class="flex flex-col gap-5">
          <div>
            <h2 class="font-bold">
              Review:
            </h2>
            <div
              class="bg-blue-950 outline-1 outline-black rounded-lg"
            >
              <p class="whitespace-pre-wrap line-clamp-4 max-w-[30ch] [overflow-wrap:anywhere]">
                {{ review }}
              </p>
            </div>
          </div>

          <div class="flex flex-row gap-10">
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
                @click="edit=false; editReviewVal = review"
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
                      @click="review = editReviewVal; open = false"
                    />
                  </div>
                </div>
              </template>
            </UModal>
          </div>
        </div>
        <TimesToBeatDisplay :game="game" />
        <!--
        <div class="flex justify-center">
          <MetacritcScoreDisplay />
        </div>
        >
        -->
      </div>
    </div>
    <div class="flex flex-col gap-2 mb-2">
      <UpdateGameModal :game="game" />
      <DeleteGameModal :game-id="game.id" />
    </div>
  </div>
</template>
