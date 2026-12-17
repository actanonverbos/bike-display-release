#include "pattern_raster.h"
#include <cmath>
#include <algorithm>
namespace pattern_raster {
using P = design_catalog::Pattern;
constexpr float pi = 3.14159265f, tau = pi * 2;
void scenes(Canvas& c, P style, float t) {
  if (style == P::Stars || style == P::Ignition) {
    const bool warm = style == P::Ignition;
    for (int i = 0; i < 64; ++i) {
      const float phase=fmodf(i*.137f+t*(warm?.23f:.16f),1), depth=phase*phase;
      const float a=i*2.39996f+(warm?t*.09f:0), r=8+depth*110, tail=std::max(4.f,r-depth*12);
      c.ink(warm?(i%3?0xFFBC54:0xFFF1CB):(i%3?0x388FA5:0xD5FAFF),sinf(phase*pi));
      c.line(80+cosf(a)*tail,60+sinf(a)*tail,80+cosf(a)*r,60+sinf(a)*r);
    }
    if (warm) for (int i=0;i<3;++i) {
      const float p=fmodf(t*.34f+i/3.f,1);
      c.ink(0xFFC96D,sinf(p*pi)*.45f); c.arc(80,60,8+p*100,0,tau);
    }
  } else if (style == P::Grid) {
    for (int row=0;row<12;++row) {
      const float z=fmodf(row/12.f+t*.24f,1), near=std::min(1.f,z+.045f);
      const float y=39+z*z*86, y2=39+near*near*86;
      for (int col=-7;col<7;++col) {
        const float drift=sinf(t*.35f)*.5f, x=80+(col+drift)*z*25, x2=80+(col+drift)*near*25;
        c.ink((row+col)%4==0?0xB7FAFF:0x278BAF,sinf(z*pi)*.8f);
        c.line(x,y,x+z*18,y); c.line(x+z*18,y,x2+near*18,y2);
      }
    }
  } else if (style == P::Disc) {
    for (int track=0;track<10;++track) {
      const float r=18+track*8+sinf(t*1.1f+track*.6f)*2;
      for (int seg=0;seg<5;++seg) {
        const float a=seg*tau/5+t*(track%2?-.55f:.7f)+track*.3f;
        c.ink(seg%2?0x62C8EC:0xE4FAFF,.2f+.6f*(.5f+.5f*sinf(a+t)));
        c.arc(80,60,r,a,a+.25f+track*.025f);
      }
    }
  } else if (style == P::Radar) {
    const float angle=t*1.7f;
    for (int trail=0;trail<18;++trail) {
      const float a=angle-trail*.025f;
      c.ink(0x36EC7D,(1-trail/18.f)*.25f); c.line(80,60,80+cosf(a)*110,60+sinf(a)*110);
    }
    for (int pulse=0;pulse<3;++pulse) {
      const float p=fmodf(t*.22f+pulse/3.f,1);
      c.ink(0x5BDB90,sinf(p*pi)*.22f); c.arc(80,60,8+p*100,angle-.9f,angle+3.3f);
    }
    for (int i=0;i<16;++i) {
      const float a=i*2.4f, r=20+i*4, age=fmodf(fmodf(angle-a,tau)+tau,tau);
      const float x=80+cosf(a)*r,y=60+sinf(a)*r;
      c.ink(0xC3FFE0,std::max(0.f,1-age/1.5f)); c.rect(x,y,2,2);
      if (age<1) { c.ink(0x36EC7D,1-age); c.arc(x,y,1+age*7,0,tau); }
    }
  }
}
void deck(Canvas& c, P style, float t) {
  if (style == P::Vortex) {
    for (int ring=0;ring<14;++ring) {
      const float phase=fmodf(ring+t*3,14)/14, r=phase*118;
      c.ink(ring%3==0?0xD6EEFF:0x32658B);
      float px=0,py=0;
      for (int n=0;n<=8;++n) {
        const float a=n*pi/4+t*.12f+phase*.55f, x=80+cosf(a)*r, y=60+sinf(a)*r*.8f;
        if (n) c.line(px,py,x,y);
        px=x; py=y;
      }
    }
  } else if (style == P::Cassette) {
    for (int x=24;x<=136;x+=112) {
      c.ink(0x456372); c.arc(x,60,29,0,tau);
      for (int i=0;i<8;++i) {
        const float a=t*1.8f+i*pi/4;
        c.ink(0xB8E6FF); c.line(x+cosf(a)*10,60+sinf(a)*10,x+cosf(a)*26,60+sinf(a)*26);
      }
    }
    c.ink(0x7BBBD9);
    for (int x=0;x<160;x+=4) { const float y=9+sinf(x*.08f-t*2)*4; c.rect(x,y,2,2); c.rect(158-x,118-y,2,2); }
  } else if (style == P::Laser) {
    for (int i=0;i<24;++i) {
      const float x=fmodf(i*19+t*22,190)-15,h=9+fabsf(sinf(i*.5f+t))*20;
      c.ink(i%4==0?0xFFDBFA:0x922D95); c.rect(x,0,1,h); c.rect(160-x,120-h,1,h);
    }
    for (int i=0;i<5;++i) { const float y=fmodf(t*24+i*24,120); c.ink(i==0?0xFF9CE7:0x4D254E); c.line(0,y,160,y-14); }
  } else if (style == P::Orbit) {
    for (int i=0;i<72;++i) {
      const float a=i*pi/36+t*.22f,r=42+sinf(i*.25f+t)*9;
      c.ink(i%6==0?0xFFF3D0:0x946B34); c.rect(80+cosf(a)*r*1.6f,60+sinf(a)*r,2,2);
    }
    c.ink(0xFFE8B2);
    for (int i=0;i<6;++i) { const float a=t*(.3f+i*.08f)+i; c.rect(80+cosf(a)*74,60+sinf(a)*54,3,3); }
  } else if (style == P::Spark) {
    for (int i=0;i<64;++i) {
      const float p=fmodf(i*13.7f+t*19,90)/90,a=i*2.39996f,r=10+p*115;
      c.ink(p<.45f?0xDBFFF0:p<.7f?0x38CDA1:0x145445);
      c.rect(80+cosf(a)*r,60+sinf(a)*r*.8f,1+p*2,1+p*2);
    }
    c.ink(0x247764);
    for (int i=0;i<8;++i) { const float x=fmodf(i*23+t*13,160); c.rect(x,2,4,1); c.rect(160-x,117,4,1); }
  } else if (style == P::Shutter) {
    for (int row=0;row<15;++row) {
      const float width=10+(sinf(t*2-row*.25f)+1)/2*55;
      c.ink(row%3==0?0xDCE8F1:0x46535E); c.rect(0,row*8,width,3); c.rect(160-width,row*8+4,width,3);
    }
  }
}
}  // namespace pattern_raster
