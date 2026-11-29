// SPDX-License-Identifier: MIT
#pragma once
namespace esphome {
template<typename... Ts> class Action { public: virtual void play(const Ts &...) = 0; };
template<class T> class Parented { protected: T *parent_{}; };
}
