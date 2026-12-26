import { HTTPMethod } from '~/types/httpMethod.ts'
import { HTTPResponseCode } from '~/types/httpResponseCode.ts'

import type { HTTPResponse } from '~/types/httpResponse.ts'

const baseUrl = 'http://localhost:1234/'
// const baseUrl = 'http://172.16.1.192/'

export async function makeHTTPGETRequest(url: string, params?: Record<string, never>): Promise<HTTPResponse> {
  let finalUrl = baseUrl + url

  if (params) {
    const searchParams = new URLSearchParams()

    Object.entries(params).forEach(([key, value]) => {
      if (value !== undefined && value !== null) {
        searchParams.append(key, String(value))
      }
    })

    const queryString = searchParams.toString()
    if (queryString) {
      finalUrl += (finalUrl.includes('?') ? '&' : '?') + queryString
    }
  }

  try {
    const fetched_response = await fetch(finalUrl)
    const body = await fetched_response.json()

    const response: HTTPResponse = { responseCode: fetched_response.status as HTTPResponseCode, body: body ? body : undefined }

    if (!fetched_response.ok) {
      console.error(`${fetched_response.statusText}: ${body}`)
    }

    return response
  } catch (e) {
    return { responseCode: HTTPResponseCode.FETCH_ERROR }
  }
}

export async function makeHTTPRequest(method: HTTPMethod, url: string, data: object): Promise<HTTPResponse> {
  if (!import.meta.client) return { responseCode: HTTPResponseCode.FETCH_ERROR }

  try {
    const fetched_response = await fetch(baseUrl + url, {
      method: method,
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify(data)
    })

    if (!fetched_response.ok) {
      console.error(`${fetched_response.statusText}: ${body}`)
    }

    const body = await fetched_response.json()
    return { responseCode: fetched_response.status as HTTPResponseCode, body: body ? body : undefined }
  } catch (error) {
    return { responseCode: HTTPResponseCode.FETCH_ERROR }
  }
}
