<script setup lang="ts">
const gameWindow = ref<HTMLCanvasElement | null>(null)
let ctx: CanvasRenderingContext2D = null

let interval = null

const dt = 1000 / 30

const WIDTH = 500
const HEIGHT = 200
const GROUND_Y = 30
let groundOffset = 0

let audio: HTMLAudioElement

let playerImg: HTMLImageElement
let sunImg: HTMLImageElement
let cloudImg: HTMLImageElement
let obstacleImg: HTMLImageElement
let obstacleLargeImg: HTMLImageElement

let cloudOffset = 0
let sunXOffset = 0
let sunYOffset = 0

let animationTimer = 0
let nextAnimationFrame = 2
let currentAnimationFrame = 1

const playStatus = ref<'Playing' | 'Not Playing' | 'Game Over'>('Not Playing')
const score = ref<number>(0)
const highscore = ref<number>(0)
const newHighscore = ref<boolean>(false)

let player = null

let key: string | null = null

enum ObstacleType {
  middle = 0,
  large = 1
}

interface Obstacle {
  x: number
  y: number
  h: number
  w: number
  type: ObstacleType
}

let obstacles: Obstacle[] = []

let obstacleTimer = 0
let nextObstacleTime = 1000
let minNextObstacleTime = 750
let maxNextObstacleTime = 3000

let obstacleSpeed = 6
const maxObstacleSpeed = 10
let objectToDestroy = -1

let gameOver = false

const handleKeyDown = (e: KeyboardEvent) => {
  if (e.key === ' ') {
    e.preventDefault()
  }
  key = e.key
}

const handleKeyUp = (_e: KeyboardEvent) => {
  key = null
}

onMounted(() => {
  const savedHighscore = localStorage.getItem('highscore')
  if (savedHighscore) {
    highscore.value = Number(savedHighscore)
  }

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

const createPlayer = () => {
  return {
    size: 64,
    x: 10,
    y: 30,
    velY: 0,
    onGround: false,
    img: null
  }
}

const startGame = () => {
  ctx = gameWindow.value?.getContext('2d')

  if (!ctx) {
    console.log('Couldn\'t find canvas context')
    return
  }

  ctx.imageSmoothingEnabled = false

  gameOver = false

  playStatus.value = 'Playing'
  newHighscore.value = false
  score.value = 0

  groundOffset = 0
  sunXOffset = 0
  sunYOffset = 0
  cloudOffset = 0

  audio = new Audio()
  audio.src = '/duckGame/jump.wav'

  playerImg = new Image()
  sunImg = new Image()
  cloudImg = new Image()
  obstacleImg = new Image()
  obstacleLargeImg = new Image()

  playerImg.src = '/duckGame/duck_run_1.png'
  sunImg.src = '/duckGame/sun.png'
  cloudImg.src = '/duckGame/cloud.png'
  obstacleImg.src = '/duckGame/cactus.png'
  obstacleLargeImg.src = '/duckGame/cactus_large.png'

  player = createPlayer()

  obstacles = []

  obstacleTimer = 0
  nextObstacleTime = 1000
  minNextObstacleTime = 750
  maxNextObstacleTime = 3000

  obstacleSpeed = 6

  interval = setInterval(loop, dt)
}

const loop = () => {
  if (playStatus.value !== 'Playing') {
    return
  }

  clearScreen()
  renderGame()

  if (gameOver) {
    playStatus.value = 'Game Over'
    if (score.value > highscore.value) {
      highscore.value = score.value
      newHighscore.value = true
      localStorage.setItem('highscore', String(highscore.value))
    }
    clearInterval(interval)
  }

  score.value += 1

  obstacleTimer += dt

  if (obstacleSpeed < maxObstacleSpeed) {
    obstacleSpeed += 0.005
  }

  groundOffset += obstacleSpeed
  cloudOffset += 1
  sunXOffset -= 0.5

  if (sunXOffset > -((WIDTH + 200) / 2)) {
    sunYOffset -= 0.12
  } else {
    sunYOffset += 0.12
  }

  if (obstacleTimer >= nextObstacleTime) {
    const type = Math.floor(Math.random() * 2)

    obstacles.push({
      x: WIDTH,
      y: GROUND_Y,
      w: ((type === 0) ? 20 : 21) * 1.5,
      h: ((type === 0) ? 25 : 32) * 1.5,
      type: type
    })

    obstacleTimer = 0
    nextObstacleTime = (Math.floor(Math.random() * (maxNextObstacleTime - minNextObstacleTime)) + minNextObstacleTime)

    if (maxNextObstacleTime > minNextObstacleTime) {
      maxNextObstacleTime -= 40
    }
    minNextObstacleTime -= 3
  }

  player.onGround = player.y <= GROUND_Y - 5

  if (!player.onGround) {
    player.velY -= 1.5
  } else {
    player.velY = 0
  }

  if (key === ' ' && player.onGround) {
    player.velY = 15
    audio.play()
  }

  player.y += player.velY

  for (let i = 0; i < obstacles.length; i += 1) {
    obstacles[i].x -= obstacleSpeed

    if (obstacles[i].x < 0 - obstacles[i].w) {
      objectToDestroy = i
    }

    if (obstacles[i] && checkForCollision(obstacles[i])) {
      gameOver = true
      playerImg.src = '/duckGame/duck_dead.png'
      audio.src = '/duckGame/game_over.wav'
      audio.play()
    }
  }

  if (objectToDestroy != -1) {
    obstacles.splice(objectToDestroy, 1)
    objectToDestroy = -1
  }
}

const renderGame = () => {
  // Render ground
  ctx.fillStyle = 'white'
  ctx.fillRect(0, HEIGHT - GROUND_Y, WIDTH, 1)

  for (let x = -Math.floor(groundOffset % 40); x < WIDTH; x += 40) {
    ctx.fillRect(x, HEIGHT - GROUND_Y + 6, 6, 2)
    ctx.fillRect(x + 13, HEIGHT - GROUND_Y + 11, 5, 2)
  }

  for (let i = 0; i < obstacles.length; i++) {
    if (obstacles[i].type === ObstacleType.middle) {
      ctx.drawImage(obstacleImg, obstacles[i].x, HEIGHT - obstacles[i].y - obstacles[i].h, obstacles[i].w, obstacles[i].h)
    } else if (obstacles[i].type === ObstacleType.large) {
      ctx.drawImage(obstacleLargeImg, obstacles[i].x, HEIGHT - obstacles[i].y - obstacles[i].h, obstacles[i].w, obstacles[i].h)
    }
  }

  ctx.drawImage(sunImg, (WIDTH + 50 + sunXOffset), 100 + sunYOffset, 32, 32)
  ctx.drawImage(cloudImg, (100 + cloudOffset) % (WIDTH + WIDTH / 2) - 64, 70, 64, 32)
  ctx.drawImage(cloudImg, (400 + cloudOffset) % (WIDTH + WIDTH / 2) - 64 * 1.5, 30, 64 * 1.5, 32 * 1.5)
  ctx.drawImage(cloudImg, (280 + cloudOffset) % (WIDTH + WIDTH / 2) - 64 * 0.8, 40, 64 * 0.8, 32 * 0.8)

  // Render player
  ctx.drawImage(playerImg, player.x, HEIGHT - player.y - player.size, 64, 64)

  if (player.onGround) {
    animationTimer += 1
    if (animationTimer > nextAnimationFrame) {
      currentAnimationFrame = currentAnimationFrame % 4 + 1
      animationTimer = 0
      playerImg.src = `/duckGame/duck_run_${currentAnimationFrame}.png`
    }
  } else {
    animationTimer = 0
    playerImg.src = '/duckGame/duck_jump.png'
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

const checkForCollision = (obstacle: Obstacle) => {
  const pad = 8
  return (
    player.x + pad < obstacle.x + obstacle.w - pad
    && player.x + player.size - pad > obstacle.x + pad
    && player.y + pad < obstacle.y + obstacle.h - pad
    && player.y + player.size - pad > obstacle.y + pad
  )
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
          <div class="flex items-center gap-2">
            <UBadge
              variant="soft"
              color="neutral"
              :label="`HIGHSCORE : ${String(highscore).padStart(5, '0')}`"
            />
            <UBadge
              variant="soft"
              color="primary"
              :label="`SCORE: ${String(score).padStart(5, '0')}`"
            />
          </div>
        </div>
      </template>

      <div class="relative flex justify-center">
        <div
          :class="[
            'absolute top-0 w-full h-full transition-all duration-500 bg-black rounded-lg',
            playStatus === 'Game Over' ? 'opacity-40' : 'opacity-0']"
        />
        <div
          v-if="playStatus === 'Game Over'"
          class="absolute w-full h-full z-10"
        >
          <div class="pt-10 text-3xl text-primary">
            GAME OVER
          </div>
          <UButton
            icon="i-ui-reload"
            variant="ghost"
            class="mt-10 items-center justify-center size-16"
            :ui="{
              leadingIcon: 'size-16'
            }"
            @click="startGame()"
          />
          <div
            v-if="newHighscore"
            class="pt-5 text-xs text-white"
          >
            NEW HIGHSCORE!!!
          </div>
        </div>
        <div
          v-else-if="playStatus === 'Not Playing'"
          class="absolute w-full h-full z-10 flex justify-center items-center"
        >
          <UButton
            icon="i-ui-play"
            variant="ghost"
            class="size-16 items-center justify-center"
            :ui="{
              leadingIcon: 'size-16'
            }"
            @click="startGame"
          />
        </div>
        <canvas
          ref="gameWindow"
          :width="WIDTH"
          :height="HEIGHT"
          class="w-full h-auto border border-default bg-elevated  rounded-lg [image-rendering:pixelated]"
        />
      </div>
    </UCard>
  </div>
</template>
