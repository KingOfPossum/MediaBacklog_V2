import type { HTTPResponseCode } from './httpResponseCode'

export type HTTPResponse = {
  responseCode: HTTPResponseCode
  body?: string
}
