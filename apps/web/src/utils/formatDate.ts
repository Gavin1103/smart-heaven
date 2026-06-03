/**
 * Date formatting utilities for nl-NL locale display.
 *
 * Centralised here so the locale string and options are defined
 * in one place instead of being repeated across every view.
 */

/**
 * Formats an ISO timestamp as a short date + short time string.
 * Returns '—' for null / undefined values.
 *
 * Example output: "12-05-25, 14:33"
 */
export function formatDate(val?: string | null): string {
  if (!val) return '—'
  return new Date(val).toLocaleString('nl-NL', {
    dateStyle: 'short',
    timeStyle: 'short',
  })
}

/**
 * Formats an ISO timestamp as a short date + medium time string (with seconds).
 * Used in log tables where second-level precision matters.
 *
 * Example output: "12-05-25, 14:33:07"
 */
export function formatLogDate(val: string): string {
  return new Date(val).toLocaleString('nl-NL', {
    dateStyle: 'short',
    timeStyle: 'medium',
  })
}
