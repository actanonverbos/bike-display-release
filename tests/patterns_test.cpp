#include "pattern_raster.h"
#include "design_options.h"
#include <array>
#include <cassert>
#include <cstring>
#include <fstream>
#include <set>
#include <string>
#include <iostream>

int main(int argc,char** argv) {
  constexpr int count=pattern_raster::kWidth*pattern_raster::kHeight;
  std::array<uint16_t,count+2> storage;
  std::array<uint16_t,count> repeat;
  std::set<std::string> ids,layouts;
  std::set<uint64_t> signatures;
  for(int i=0;i<design_catalog::kLayoutCount;++i)
    assert(layouts.insert(design_catalog::layoutId(static_cast<design_catalog::Layout>(i))).second);
  for(int i=0;i<design_catalog::kPatternCount;++i) {
    const auto pattern=static_cast<design_catalog::Pattern>(i);
    assert(ids.insert(design_catalog::patternId(pattern)).second);
    uint64_t prior=0;
    for(float time : {0.f,.083f,1.25f,3.2f,9.8f,65535.f}) {
      storage.fill(0xA55A);
      pattern_raster::Canvas canvas(storage.data()+1);
      pattern_raster::Canvas other(repeat.data());
      pattern_raster::draw(canvas,pattern,time);
      pattern_raster::draw(other,pattern,time);
      assert(storage.front()==0xA55A && storage.back()==0xA55A);
      assert(memcmp(storage.data()+1,repeat.data(),count*2)==0);
      uint64_t hash=1469598103934665603ULL;
      int visible=0;
      for(int j=1;j<=count;++j) { hash=(hash^storage[j])*1099511628211ULL;visible+=storage[j]!=0; }
      assert(visible>15);
      if(time==1.25f)assert(signatures.insert(hash).second);
      if(prior)assert(hash!=prior);
      prior=hash;
      canvas.level=0;pattern_raster::draw(canvas,pattern,time);
      for(int j=1;j<=count;++j)assert(storage[j]==0);
    }
    if(argc>1) {
      pattern_raster::Canvas canvas(storage.data()+1);
      pattern_raster::draw(canvas,pattern,1.25f);
      std::ofstream output(std::string(argv[1])+"/"+design_catalog::patternId(pattern)+".ppm",std::ios::binary);
      output<<"P6\n160 120\n255\n";
      for(int j=1;j<=count;++j) {
        const uint16_t v=storage[j];
        const char rgb[]={static_cast<char>(((v>>11)&31)*255/31),
            static_cast<char>(((v>>5)&63)*255/63),static_cast<char>((v&31)*255/31)};
        output.write(rgb,3);
      }
    }
  }
  assert(design_options::backgroundOpacity(0)==0);
  assert(design_options::backgroundOpacity(100)==255);
  assert(design_options::backgroundOpacity(255)==255);
  std::cout<<"13 unique layouts; 21 distinct animated patterns; bounds, determinism and off-state passed\n";
}
