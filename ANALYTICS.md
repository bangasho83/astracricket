# Astra Cricket analytics • schema 1

The game uses the existing GTM-P3G6BDKJ bootstrap. The analytics module calls the Google tag through `gtag('event', name, parameters)` with `send_to` set to `G-7M8XD34G1W`. Do not add a second event forwarding rule for these events. No new library, manual page view or property configuration is included.

Custom events use the canonical play URL. The Google tag still reads campaign attribution from the original landing page. The module does not forward raw query strings, clipboard contents, contacts, scorecard images or user-entered text. The existing site's consent configuration governs Google tag behavior. This module does not establish consent. Set `window.astraAnalyticsEnabled = false` before the game loads to suppress all 15 game events. This switch does not disable the site's separate GTM tags.

## Event dictionary

All events include game_version and schema_version. Match-scoped events include a random match_id and a page-local match_number. Use match_id for joining raw event exports, never as a GA4 custom dimension. Scores are cumulative. Runs are per delivery.

| Event | Trigger | Additional data |
|---|---|---|
| game_loaded | Player assets ready, once per page | load_time_ms from navigation start |
| game_start | New innings, including replays | target_runs, guide_enabled, sound_enabled |
| ball_result | Once per settled delivery | Score fields and delivery fields below |
| boundary_scored | Four or six | Delivery fields, boundary_type |
| wicket_lost | Bowled or caught | Delivery fields, score, wickets, dismissal_type |
| game_complete | Terminal delivery settles | Summary fields below |
| game_win | Target reached | Same summary |
| game_loss | All out or no balls left | Same summary plus loss_reason and runs_short |
| game_replay | New match after a completed match | previous_result, previous_score on the new match |
| game_abandon_signal | Unfinished innings hidden or page exited | Score fields, match_phase. Once per settled ball count |
| settings_change | Guide or sound changed | setting_name, setting_value (on or off) |
| share_menu_open | Opened by tap or S | result, score |
| share_option_select | Photo, message or save selected | share_mode, result |
| share | Native share promise fulfilled | method, content_type, share_mode, result, link_included |
| sponsor_impression | Placement met visibility threshold | brand, placement, ball_number, minimum_visible_ms |

- Score fields include score, wickets, balls_played, balls_remaining and runs_required.
- Delivery fields include ball_number, delivery_type, speed_kmh, recommended_shot, shot_type, timing_quality, runs, outcome and guide_enabled. Signed timing_ms measures offset from the ideal tap, negative for early. Untapped deliveries use shot_type = none and omit timing_ms. distance_m is present only where the simulation provides it. Shot values are off_drive, straight_drive, leg_drive, off_cut and leg_cut.
- Summary fields include the score fields plus result, duration_sec excluding pauses, fours and sixes. Boolean flags use 1 or 0.
- Count game_complete alone for total completions. game_win and game_loss are subsets. Match starts without completion after the session closes are potential abandonments. A hidden tab alone is inconclusive.
- The share event confirms OS handoff only. Cancels, downloads, link copies and failed requests do not count. The OS does not reveal the selected destination.

## Sponsor counting

One continuous second requires a visible document, at least 99% of the game canvas in the viewport and no pause or settings overlay. If IntersectionObserver is unavailable, the game skips impressions. The timer starts after a rendering opportunity and resets on interruption. Pitch placements are qualified during the delivery and aerial placements during the result only. Skipping the result early can prevent a count.

Pitch and aerial boards and grass count once per brand, placement and match. The speed display and four, six and wicket banners count once per qualifying delivery. This measures the opportunity to see a placement. It cannot measure eye contact or pixel-level occlusion by a player. It is unsuitable as an independently audited impression count.

## Verification and reporting

Run `node art/analyticscheck.cjs` from the repository root with the canvas dependency in README.md. It uses a local sink, fake time, visibility transitions, two seeded matches and mocked sharing. For local renderer timings use `node art/analyticscheck.cjs index.html --benchmark`. No network events are sent by either test.

After release, verify game_start, ball_result and game_complete in GA4 DebugView using a debug device. Confirm the measurement ID, event counts and active consent state in Tag Assistant. In GA4 Admin the suggested key events are game_start, game_complete, game_win and share. Recommended event-scoped dimensions include result, shot_type, delivery_type, timing_quality, outcome, loss_reason, share_mode, brand and placement. Suggested custom metrics include score, balls_played, speed_kmh, distance_m and duration_sec. Use event-specific filters for totals to avoid summing cumulative scores across deliveries.
