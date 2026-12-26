export enum HTTPResponseCode {
  OK = 200,
  BAD_REQUEST = 400,
  NOT_FOUND = 404,
  SERVER_ERROR = 500,
  // This is not a real response code. Just used if there is an error while fetching the response
  FETCH_ERROR = -1
}
