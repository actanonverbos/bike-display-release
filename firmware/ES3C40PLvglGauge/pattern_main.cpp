#include "pattern_raster.h"
#include "lattice_wave.h"
#include <cmath>
#include <initializer_list>
namespace pattern_raster {
using P = design_catalog::Pattern;
void draw(Canvas& c, P style, float t) {
  c.clear();
  if (style >= P::Vortex) { deck(c, style, t); return; }
  if (style >= P::Disc && style <= P::Radar && style != P::NightDrive) {
    scenes(c, style, t); return;
  }
  if (style == P::Matrix || style == P::Rain) {
    for (int col = 0; col < 27; ++col) {
      const float head = fmodf(col * 37 + t * (26 + col % 5 * 7), 150);
      for (int row = style == P::Matrix ? -1 : 0; row < (style == P::Matrix ? 17 : 12); ++row) {
        const float y = style == P::Matrix ? row * 8
            : fmodf(col * 31 + t * (20 + col % 4 * 8) - row * 8 + 1008, 144) - 12;
        const float age = fmodf(head - y + 150, 150);
        if (style == P::Matrix) c.ink(age < 8 ? 0xD6FFE7 : age < 35 ? 0x36EC7D : age < 72 ? 0x148B43 : 0x062D17);
        else c.ink(row == 0 ? 0xEFFFF5 : 0x36EC7D, row == 0 ? 1 : (12.f - row) / 15.f);
        c.glyph(col * 6, y, style == P::Matrix
            ? col * 13 + (row + 330) * 7 + (int)(t * 5) : col * 3 + row, style == P::Rain);
      }
    }
  } else if (style == P::Spectrum || style == P::Stereo || style == P::DigitalDeck) {
    const int count = style == P::Stereo ? 32 : 27;
    for (int i = 0; i < count; ++i) {
      if (style == P::DigitalDeck) {
        const int h = 8 + (sinf(i * .6f + t * 4) + 1) * 13;
        c.ink(0x29414D); c.rect(i * 6, 0, 4, h);
        c.ink(0xDCECFF); c.rect(i * 6, 120 - h, 4, h);
      } else if (style == P::Stereo) {
        const float h = 5 + fabsf(sinf(t * 2 + i * .32f) * cosf(t * .7f - i * .16f)) * 46;
        for (int y = 0; y < h; y += 3) {
          c.ink(y > 35 ? 0xFFF7CF : y > 20 ? 0xFFC655 : 0xB76A1E);
          c.rect(i * 5, 59 - y, 3, 2); c.rect(i * 5, 61 + y, 3, 2);
        }
      } else {
        const int h = 6 + fabsf(sinf(i * .31f + t * 3) + sinf(i * .72f - t * 2)) * 23;
        for (int j = 0; j < h; ++j) {
          const uint32_t rgb = j > 30 ? 0xFF6D35 : j > 15 ? 0xFFC050 : 0xFFF0AF;
          c.ink(rgb); c.rect(i * 6, 119 - j * 2, 4, 1);
          c.ink(rgb, .25f); c.rect(i * 6, j * 2, 4, 1);
        }
        c.ink(0xFFF8DA); c.rect(i * 6, 115 - h * 2, 4, 1);
      }
    }
  } else if (style == P::Scope || style == P::Tape) {
    for (int band = 0; band < (style == P::Scope ? 4 : 9); ++band) {
      c.ink(style == P::Scope ? (band ? 0x61D7FF : 0x92ECFF) : (band % 3 ? 0x61D7FF : 0xD5FAFF),
            style == P::Scope ? (band ? .3f - band * .06f : 1) : .2f + band * .07f);
      float previous = 60;
      for (int x = 0; x <= 160; x += 2) {
        const float y = style == P::Scope
            ? 60 + sinf(x * .065f - t * 2 + band * .4f) * sinf(x * .02f + t * .6f) * 34
            : 60 + sinf(x * .035f - t * 1.7f + band * .18f) * 22 + sinf(x * .07f + t * .7f) * 8 + (band - 4) * 4;
        if (x) c.line(x - 2, previous, x, y);
        previous = y;
      }
    }
    if (style == P::Scope) {
      c.ink(0x173B47);
      for (int x = 0; x < 160; x += 8) for (int y = 0; y < 120; y += 8) c.pixel(x, y);
    }
  } else if (style == P::NightDrive) {
    if (!c.keepHorizon) {
    c.ink(0x28505D);
    for (int y = -16; y < 0; ++y) {
      const float span = sqrtf(256.f - y * y);
      c.rect(80 - span, 37 + y, span * 2, 1);
    }
    c.ink(0x326A81);
    const int points[][2] = {{8,59},{26,44},{40,53},{60,40},{80,53},{104,38},{123,51},{146,42},{154,58}};
    for (int i = 1; i < 9; ++i) c.line(points[i-1][0], points[i-1][1], points[i][0], points[i][1]);
    c.ink(0x2B657C); for (int i = 0; i < 45; ++i) c.pixel(i * 41 % 160, i * 17 % 42);
    }
    c.ink(0x1D506E);
    for (int i = 0; i < 8; ++i) { const float z = fmodf(i + t * 2, 8) / 8; c.line(0, 60 + z*z*70, 160, 60 + z*z*70); }
    c.ink(0x449CC4); for (int x : {-80,0,35,125,160,240}) c.line(80,60,x,120);
    c.ink(0xC9ECFF);
    for (int i = 0; i < 6; ++i) { const float z=fmodf(i+t*2,6)/6; c.rect(79-z,63+z*z*60,2+z*2,1+z*4); }
  } else if (style == P::City) {
    const uint32_t colours[] = {0x102C3C,0x1B4E64,0x277B91};
    for (int layer = 0; layer < 3; ++layer) for (int i = -1; i < 14; ++i) {
      const float x = fmodf(fmodf(i*19-t*(5+layer*9),266)+266,266)-28;
      const int h = 12 + ((i+14)*17+layer*23)%47;
      c.ink(colours[layer]); c.rect(x,120-h-layer*14,15,h+layer*14);
      c.ink(layer==2 ? 0xA5EDFF : 0x3C8BA5);
      for (int y=0;y<h-4;y+=6) for (int k=0;k<3;++k)
        if ((i+y+k)%3) c.rect(x+2+k*4,118-h-layer*14+y,1,2);
    }
  } else if (style == P::Lattice) {
    const float cosine = cosf(t * 3), sine = sinf(t * 3);
    for (int y=0;y<120;y+=5) for (int x=0;x<160;x+=5) {
      const auto& phase = kLatticeWave[(y / 5) * 32 + x / 5];
      const float wave=(phase[0]*cosine-phase[1]*sine+1)/2, size=1+wave*2;
      c.ink(wave>.85f ? 0xFFF1BF : 0xFFB21C,.1f+wave*.8f);
      c.rect(x+(4-size)/2,y+(4-size)/2,size,size);
    }
  }
}
}  // namespace pattern_raster
