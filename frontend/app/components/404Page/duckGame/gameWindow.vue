<script setup lang="ts">
const gameWindow = ref<HTMLCanvasElement | null>(null)
let ctx: CanvasRenderingContext2D = null

let interval = null

const WIDTH = 500
const HEIGHT = 200

let player: HTMLImageElement

const playStatus = ref<'Playing' | 'Not Playing'>('Not Playing')
const score = ref<number>(0)

let x = 50
let y = 50

let key: string | null = null

window.addEventListener('keydown', e => {
  key = e.key
})

window.addEventListener('keyup', e => {
  key = null
})

const startGame = () => {
  ctx = gameWindow.value?.getContext('2d')

  if (!ctx) {
    console.log('Couldn\'t find canvas context')
    return
  }

  ctx.imageSmoothingEnabled = false

  console.log('Starting game')
  playStatus.value = 'Playing'

  player = new Image()
  player.src = '/duckGame/duck.png'

  interval = setInterval(loop, 1000 / 30)
}

const loop = () => {
  console.log('Game Loop')
  clearScreen()

  ctx.drawImage(player, x, y, 64, 64)

  score.value += 1

  if (key) {
    switch (key) {
      case 'ArrowUp':
        y -= 1
        break
      case 'ArrowDown':
        y += 1
        break
      case 'ArrowLeft':
        x -= 1
        break
      case 'ArrowRight':
        x += 1
        break
    }
  }
}

const clearScreen = () => {
  const canvas = gameWindow.value
  const ctx = canvas?.getContext('2d')

  if (!canvas || !ctx) {
    return
  }

  ctx.clearRect(0, 0, WIDTH, HEIGHT)
}
</script>

<template>
  <div>
    <UCard class="w-full max-w-2xl mx-auto">
      <template #header>
        <div class="flex justify-between">
          <div class="flex gap-2 items-center justify-center">
            <UIcon
              name="i-ui-games"
              class="size-5 text-primary"
            />
            <span class="font-semibold">Duck Game</span>
          </div>

          <div>
            <UButton
              icon="i-ui-play"
              variant="subtle"
              :disabled="playStatus === 'Playing'"
              @click="startGame"
            />
          </div>

          <div class="flex items-center gap-2">
            <UBadge
              variant="soft"
              color="neutral"
            >
              HIGHSCORE: 00000
            </UBadge>
            <UBadge
              variant="soft"
              color="primary"
              :label="`SCORE: ${String(score).padStart(5, '0')}`"
            />
          </div>
        </div>
      </template>

      <div class="relative flex justify-center">
        <canvas
          ref="gameWindow"
          :width="WIDTH"
          :height="HEIGHT"
          class="w-full h-auto border border-default bg-elevated rounded-lg [image-rendering:pixelated]"
        />
      </div>
    </UCard>
  </div>
</template>
