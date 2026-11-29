// SPDX-License-Identifier: MIT
#pragma once
enum { ESP_SLEEP_WAKEUP_UNDEFINED, ESP_SLEEP_WAKEUP_EXT0, ESP_SLEEP_WAKEUP_EXT1, ESP_SLEEP_WAKEUP_TIMER };
inline int wake_cause = ESP_SLEEP_WAKEUP_UNDEFINED;
inline int esp_sleep_get_wakeup_cause() { return wake_cause; }
