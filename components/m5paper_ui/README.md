# M5Paper frame scheduling

Original **MIT** component for coordinating LVGL with the M5Paper's slow
E-Paper updates. Visual elements, layouts, hit testing and pages belong to
ESPHome's LVGL component. This component schedules complete physical frames.

```yaml
m5paper_ui:
  id: frames
  display_id: epaper
  debounce: 100ms
  min_interval: 250ms
  max_delay: 1s

lvgl:
  on_draw_end:
    - m5paper_ui.request_update: frames
```

`request_update` coalesces completed LVGL frames. After a quiet period of
`debounce`, the newest framebuffer is sent to the display. `max_delay` prevents
continuous changes from postponing a frame indefinitely; `min_interval` still
limits the physical update rate and starts after the preceding blocking update
has finished. Unchanged LVGL frames are not currently compared or discarded.

Use `m5paper_ui.flush` after pausing LVGL and before deep sleep to send a pending
frame immediately. A flush with no pending frame does nothing. The display
driver owns bounded transport recovery; the scheduler does not retry a failed
frame indefinitely. `pending()` and `get_render_count()` expose its state.

The [base package](../../packages/m5paper-lvgl.yaml) combines this with board
wiring, portrait touch mapping, battery protection, inactivity sleep, wake pins
and diagnostics. Application widgets remain in ordinary YAML. The
[demo pages](../../packages/demo-pages.yaml) contain no application entities.

This component is original code, rather than a copy of another UI manager.
Its license is the repository's [MIT license](../../LICENSE). Dependencies keep
their own licenses; see [LICENSES.md](../../LICENSES.md).

Host tests cover frame coalescing, rate limiting after a blocking waveform,
bounded postponement, sleep flushing and uptime rollover. Display and touch
behavior are also tested through the actual corresponding drivers.
