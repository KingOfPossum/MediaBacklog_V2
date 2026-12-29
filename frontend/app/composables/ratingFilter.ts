export const useRatingFilter = () => {
  const minRating = useState('minRating', () => { return 0 })
  const maxRating = useState('maxRating', () => { return 25 })

  const resetRatingFilter = () => {
    minRating.value = 0
    maxRating.value = 25
  }

  return { minRating, maxRating, resetRatingFilter }
}
