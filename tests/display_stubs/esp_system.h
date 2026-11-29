// SPDX-License-Identifier: MIT
#pragma once
constexpr int ESP_RST_DEEPSLEEP = 5;
inline int reset_reason = 0;
inline int esp_reset_reason() { return reset_reason; }
