import { makeHTTPGETRequest } from '~/utils/http.ts'
import { convertToPlayStatus } from '~/types/playStatus.ts'

export const useGames = () => {
  const games = useState('games', () => { return [] })

  const loadGames = async () => {
    const response: HTTPResponse = await makeHTTPGETRequest('library/games')

    if (response.responseCode !== HTTPResponseCode.OK || !response.body) {
      return
    }

    const newGames: Game[] = []

    for (const game of response.body) {
      const newGame: Game = {
        id: game['library_id'] ? game['library_id'] : 1,
        name: game['game_infos']['name'],
        img: game['igdb_infos']['cover_url'],
        status: convertToPlayStatus(game['status']),
        mainStoryLength: game['game_infos']['main_story_length'] > 0 ? Math.trunc(game['game_infos']['main_story_length'] / 3600) : -1,
        mainExtraLength: game['game_infos']['main_extra_length'] > 0 ? Math.trunc(game['game_infos']['main_extra_length'] / 3600) : -1,
        completionistLength: game['game_infos']['completionist_length'] > 0 ? Math.trunc(game['game_infos']['completionist_length'] / 3600) : -1,
        consoles: game['consoles'],
        rating: game['rating'],
        review: game['review'],
        date: game['add_date'],
        start_date: game['start_date'],
        finish_date: game['finish_date'],
        summary: game['igdb_infos']['summary'],
        platforms: game['igdb_infos']['platforms'],
        genres: game['igdb_infos']['genres']
      }
      newGames.push(newGame)
    }

    games.value = newGames
  }

  return { games, loadGames }
}
