<script setup lang="ts">
const gameWindow = ref<HTMLCanvasElement | null>(null)
let ctx: CanvasRenderingContext2D = null

let interval = null

const dt = 1000 / 30

const WIDTH = 500
const HEIGHT = 200
const GROUND_Y = 30

let playerImg: HTMLImageElement

const playStatus = ref<'Playing' | 'Not Playing'>('Not Playing')
const score = ref<number>(0)

const player = {
  size: 64,
  x: 0,
  y: 30,
  velY: 0,
  onGround: false,
  img: null
}

let key: string | null = null

interface Obstacle {
  x: number
  y: number
  h: number
  w: number
}

const obstacles: Obstacle[] = []

let obstacleTimer = 0
let nextObstacleTime = 1000
let obstacleSpeed = 4
let objectToDestroy = -1

const handleKeyDown = (e: KeyboardEvent) => {
  key = e.key
}

const handleKeyUp = (_e: KeyboardEvent) => {
  key = null
}

onMounted(() => {
  window.addEventListener('keydown', handleKeyDown)

  window.addEventListener('keyup', handleKeyUp)
})

onBeforeUnmount(() => {
  window.removeEventListener('keydown', handleKeyDown)
  window.removeEventListener('keyup', handleKeyUp)

  if (interval) {
    clearInterval(interval)
  }
})

const startGame = () => {
  ctx = gameWindow.value?.getContext('2d')

  if (!ctx) {
    console.log('Couldn\'t find canvas context')
    return
  }

  ctx.imageSmoothingEnabled = false

  playStatus.value = 'Playing'

  playerImg = new Image()
  playerImg.src = '/duckGame/duck.png'

  interval = setInterval(loop, dt)
}

const loop = () => {
  clearScreen()
  renderGame()

  score.value += 1

  obstacleTimer += dt

  if (obstacleTimer >= nextObstacleTime) {
    const height = Math.floor(Math.random() * 60) + 40

    obstacles.push({
      x: WIDTH - 50,
      y: HEIGHT - GROUND_Y - height,
      w: 20,
      h: height
    })

    obstacleTimer = 0
    nextObstacleTime = (Math.floor(Math.random() * 15) + 10) * 100
    console.log(nextObstacleTime)
  }

  player.onGround = player.y <= GROUND_Y

  if (!player.onGround) {
    player.velY -= 1
  } else {
    player.velY = 0
  }

  if (key === ' ' && player.onGround) {
    player.velY = 12
  }

  player.y += player.velY

  for (let i = 0; i < obstacles.length; i += 1) {
    obstacles[i].x -= obstacleSpeed

    if (obstacles[i].x < 0 - obstacles[i].w) {
      objectToDestroy = i
    }
  }

  if (objectToDestroy != -1) {
    obstacles.splice(objectToDestroy, 1)
    objectToDestroy = -1
  }

  console.log(obstacles)
}

const renderGame = () => {
  // Render player
  ctx.drawImage(playerImg, player.x, HEIGHT - player.y - player.size, 64, 64)

  // Render ground
  ctx.fillStyle = 'white'
  ctx.fillRect(0, HEIGHT - GROUND_Y, WIDTH, 1)

  ctx.fillStyle = 'primary'
  for (let i = 0; i < obstacles.length; i++) {
    ctx.fillRect(obstacles[i].x, obstacles[i].y, obstacles[i].w, obstacles[i].h)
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
