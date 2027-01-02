<script setup lang="ts">
const props = defineProps<{ game: Game }>()
</script>

<template>
  <div class="flex flex-col gap-2">
    <h2 class="font-bold">
      User:
    </h2>
    <div class="bg-accented/50 outline-2 outline-double outline-neutral-700 rounded-lg p-2">
      <div class="flex flex-row gap-5">
        <h2>Status:</h2>
        <StatusDisplay :status="game.status" />
      </div>
      <div class="flex flex-row gap-6">
        <h1>
          Rating:
        </h1>
        <RatingDisplay
          v-if="game.status === PlayStatus.Completed"
          :rating="game.rating"
          class="mt-1"
        />
        <p v-else>
          N/A
        </p>
      </div>
      <div
        v-if="game.status === PlayStatus.Started || game.status === PlayStatus.Completed"
        class="flex flex-row gap-3"
      >
        <p>
          Started:
        </p>
        <p>
          {{ game.start_date }}
        </p>
      </div>
      <div
        v-if="game.status === PlayStatus.Completed"
        class="flex flex-row gap-2"
      >
        <p>
          Finished:
        </p>
        <p>
          {{ game.finish_date }}
        </p>
      </div>
      <div class="flex flex-row gap-8">
        <p>
          Added:
        </p>
        <p>
          {{ game.date }}
        </p>
      </div>
      <div class="flex flex-row gap-2">
        <h2>
          Console:
        </h2>
        <ConsolesDisplay :consoles="game.consoles" />
      </div>
    </div>
  </div>
</template>
