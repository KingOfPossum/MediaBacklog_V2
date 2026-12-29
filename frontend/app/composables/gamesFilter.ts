import { searchBar } from '~/composables/searchBar.ts'
import { useGames } from '~/data/games.ts'
import { useConsoleFilter } from '~/composables/consoleFilter.ts'
import { useStatusFilter } from '~/composables/statusFilter.ts'
import { useTimeFilter } from '~/composables/timeFilter.ts'
import { useTimeSort } from '~/composables/timeSort.ts'
import { useRatingFilter } from '~/composables/ratingFilter.ts'
import { useRatingSort } from '~/composables/ratingSort.ts'
import { useDateSort } from '~/composables/dateSort.ts'
import {SortType} from "~/types/sortType.ts";

export const useGamesFilter = () => {
  const { searchQuery } = searchBar()
  const { activatedConsoles, resetConsoleFilter } = useConsoleFilter()
  const { activatedStatus, resetStatusFilter } = useStatusFilter()
  const { timeRange, resetTimeFilter } = useTimeFilter()
  const { minRating, maxRating, resetRatingFilter } = useRatingFilter()
  const { sortTimeAscending } = useTimeSort()
  const { sortRatingAscending } = useRatingSort()
  const { sortDateAscending } = useDateSort()
  const { games } = useGames()

  const sortBy = useState('sortBy', () => {
    return SortType.RATING
  })

  const resetFilter = () => {
    searchQuery.value = ''
    resetConsoleFilter()
    resetStatusFilter()
    resetTimeFilter()
    resetRatingFilter()
  }

  const filteredGames = computed(() => {
    return games.value.filter((item) => {
      const searchFilter = (searchQuery.value.length > 0 && item.name.toLowerCase().includes(searchQuery.value.toLowerCase())) || searchQuery.value.length === 0
      const consoleFilter = item.consoles.some(console => activatedConsoles.value.includes(console))
      const statusFilter = activatedStatus.value.includes(PlayStatus[item.status])
      const timeFilter = (item.mainStoryLength === -1) || (item.mainStoryLength > timeRange.value[0] && ((item.mainStoryLength < timeRange.value[1]) || (timeRange.value[1] >= 50)))
      const ratingFilter = (item.rating >= minRating.value && item.rating <= maxRating.value) || (item.rating <= 0)

      return searchFilter && consoleFilter && statusFilter && timeFilter && ratingFilter
    }).sort((a: Game, b: Game) => {
      if (sortBy.value === SortType.RATING) {
        if (sortRatingAscending.value) {
          return a.rating - b.rating
        }
        return b.rating - a.rating
      } else if (sortBy.value === SortType.TIME) {
        if (sortTimeAscending.value) {
          return a.mainStoryLength - b.mainStoryLength
        }
        return b.mainStoryLength - a.mainStoryLength
      } else if (sortBy.value === SortType.DATE) {
        if (sortDateAscending.value) {
          return new Date(a.date).getTime() - new Date(b.date).getTime()
        }
        return new Date(b.date).getTime() - new Date(a.date).getTime()
      }
    })
  })

  return { filteredGames, sortBy, resetFilter }
}
