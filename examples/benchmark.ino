#include <TFT_eSPI.h>
#include <gfx-ui.h>
#include "benchmark.h"

TFT_eSPI tft;
GfxUI    ui(tft);

Box      card;
Text     label;
Button   btn(ui);

void setup() {
    Serial.begin(115200);
    tft.init();
    tft.setRotation(1);

    ui.bgColor    = TFT_NAVY;
    ui.direction  = FlexDirection::Column;
    ui.padding    = EdgeInsets(16);

    card.bgColor      = TFT_WHITE;
    card.borderRadius = 8;
    card.padding      = EdgeInsets(12);

    label.text  = "Benchmark Test";
    label.color = TFT_BLACK;

    btn.label.text = "Run";
    btn.bgColor    = TFT_DARKGREY;
    btn.padding    = EdgeInsets(8, 16);

    card.addChild(&label);
    ui.addChild(&card);
    ui.addChild(&btn);

    ui.render();

    // run benchmark
    delay(1000);
    GfxBenchmark::Result r = GfxBenchmark::run(ui);
}

void loop() {
}
