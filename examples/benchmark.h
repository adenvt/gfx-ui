#ifndef GFX_BENCHMARK_H
#define GFX_BENCHMARK_H

#include <Arduino.h>
#include <gfx-ui.h>

class GfxBenchmark {
public:
    struct Result {
        uint32_t layoutUs;
        uint32_t renderUs;
        uint32_t totalUs;
        uint16_t widgetCount;
        uint16_t dirtyCount;
        uint32_t freeHeap;
    };

    static Result run(GfxUI &ui, bool verbose = true) {
        Result r;
        r.widgetCount = _countWidgets(ui);
        r.dirtyCount = _countDirty(ui);
        r.freeHeap = ESP.getFreeHeap();

        uint32_t t0, t1;

        // force layout dirty
        ui.setDirty();

        // measure layout
        t0 = micros();
        Rect screen(0, 0, ui.tft().width(), ui.tft().height());
        ui.layout(screen, ui.tft());
        t1 = micros();
        r.layoutUs = t1 - t0;

        // measure render
        t0 = micros();
        ui.Widget::render(ui.tft());
        t1 = micros();
        r.renderUs = t1 - t0;

        r.totalUs = r.layoutUs + r.renderUs;

        if (verbose) {
            Serial.println("=== gfx-ui Benchmark ===");
            Serial.printf("Widgets:    %d\n", r.widgetCount);
            Serial.printf("Dirty:      %d\n", r.dirtyCount);
            Serial.printf("Layout:     %lu us\n", r.layoutUs);
            Serial.printf("Render:     %lu us\n", r.renderUs);
            Serial.printf("Total:      %lu us\n", r.totalUs);
            Serial.printf("Free heap:  %lu bytes\n", r.freeHeap);
            Serial.println("========================");
        }

        return r;
    }

    static void compare(Result &before, Result &after, const char *label = "Change") {
        Serial.printf("=== %s ===\n", label);
        Serial.printf("Layout: %ld us -> %ld us (%+ld%%)\n",
            before.layoutUs, after.layoutUs,
            _pct(before.layoutUs, after.layoutUs));
        Serial.printf("Render: %ld us -> %ld us (%+ld%%)\n",
            before.renderUs, after.renderUs,
            _pct(before.renderUs, after.renderUs));
        Serial.printf("Heap:   %ld -> %ld (%+ld bytes)\n",
            before.freeHeap, after.freeHeap,
            (int32_t)after.freeHeap - (int32_t)before.freeHeap);
    }

private:
    static uint16_t _countWidgets(Widget &w) {
        uint16_t count = 1;
        for (uint8_t i = 0; i < w._childCount; i++) {
            count += _countWidgets(*w._children[i]);
        }
        return count;
    }

    static uint16_t _countDirty(Widget &w) {
        uint16_t count = w.isDirty() ? 1 : 0;
        for (uint8_t i = 0; i < w._childCount; i++) {
            count += _countDirty(*w._children[i]);
        }
        return count;
    }

    static int32_t _pct(uint32_t before, uint32_t after) {
        if (before == 0) return 0;
        return ((int32_t)after - (int32_t)before) * 100 / (int32_t)before;
    }
};

#endif
