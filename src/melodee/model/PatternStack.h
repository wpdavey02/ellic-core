// SPDX-License-Identifier: MIT
// Copyright (C) 2026 Kerem Kilic (Ellic Studio)
#pragma once
#include "melodee/model/limits.h"
#include <array>
#include <cstdint>

// Stacked patterns: the patterns a track plays together with its main one (Track::pattern), each looping at its own
// length. The main pattern is the one edited, recorded into, followed and chained; the stacked ones only play.
// A value is a pattern's index plus one, 0 an empty place, as Track::in_scene has it.
namespace melodee {

constexpr unsigned MaximumStackedPatterns = 7; // besides the main pattern, so eight sound together
using PatternStack = std::array<uint8_t, MaximumStackedPatterns>;

inline unsigned StackedPatternCount(const PatternStack& Stack) {
    unsigned Count = 0;
    for (auto Value : Stack) Count += Value != 0;
    return Count;
}

inline bool StackContains(const PatternStack& Stack, unsigned PatternIndex) {
    for (auto Value : Stack) if (Value == PatternIndex % pattern_count + 1) return true;
    return false;
}

// False when the stack is full. A pattern already there stays where it is.
inline bool AddToStack(PatternStack& Stack, unsigned PatternIndex) {
    if (StackContains(Stack, PatternIndex)) return true;
    for (auto& Value : Stack) if (!Value) { Value = uint8_t(PatternIndex % pattern_count + 1); return true; }
    return false;
}

// The patterns after it move up, so the first place is empty only when all of them are.
inline void RemoveFromStack(PatternStack& Stack, unsigned PatternIndex) {
    PatternStack Kept {};
    unsigned Count = 0;
    for (auto Value : Stack) if (Value && Value != PatternIndex % pattern_count + 1) Kept[Count++] = Value;
    Stack = Kept;
}

// A stack as one number, for a Command and for the audio thread to publish what plays.
inline uint64_t PackStack(const PatternStack& Stack) {
    uint64_t Packed = 0;
    for (unsigned Place = 0; Place < MaximumStackedPatterns; ++Place) Packed |= uint64_t(Stack[Place]) << (8 * Place);
    return Packed;
}
// Values that name no pattern, and a pattern named twice, are left out.
inline PatternStack UnpackStack(uint64_t Packed) {
    PatternStack Stack {};
    for (unsigned Place = 0; Place < MaximumStackedPatterns; ++Place) {
        const unsigned Value = unsigned(Packed >> (8 * Place)) & 0xff;
        if (Value && Value <= pattern_count) AddToStack(Stack, Value - 1);
    }
    return Stack;
}

} // namespace melodee
