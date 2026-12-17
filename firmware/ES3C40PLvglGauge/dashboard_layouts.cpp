#include "dashboard_widgets.h"

namespace dashboard_widgets {
namespace {
void performance() {
  text("RPM x1000",18,32,160,14,accent());revBar(50,false,18);
  rule(10,94,300,1);
  reading(Rpm,15,108,190,50,true);text("RPM",95,160,30,14,0xF4F7F8,true);
  rule(242,108,1,60);reading(Speed,251,112,62,32,true);
  text("km/h",252,151,60,14,accent(),true);
  rule(0,176,320,1);rule(107,183,1,57);rule(218,183,1,57);
  const char* names[]={"COOLANT","VOLT","THROTTLE"};
  const Metric metrics[]={Coolant,Voltage,Throttle};
  const char* units[]={"C","V","%"};
  for(int i=0;i<3;++i) {
    text(names[i],i*107+4,186,100,14,0xB7C1C8,true);
    reading(metrics[i],i*107+6,208,76,20,true);
    text(units[i],i*107+82,214,23,14,accent());
  }
}
void motorsport(design_catalog::Layout layout) {
  using L=design_catalog::Layout;
  if(layout==L::RoadFocus) {
    text("VEHICLE SPEED",10,33,196,14,accent(),true);
    reading(Speed,10,58,196,70,true);text("km/h",10,132,196,14,0xB7C1C8,true);
    cell(Coolant,"COOLANT",212,34,98);cell(Voltage,"VOLTAGE",212,83,98);
    text("ENGINE RPM",12,149,135,14);reading(Rpm,203,143,106,22);
    revBar(169);rule(10,207,300,1);
    text("TPS",12,214,35,14);reading(Throttle,45,210,45,20);
    text("LOAD",112,214,45,14);reading(Load,161,210,45,20);
    text("IAT",226,214,32,14);reading(Intake,263,210,43,20);
  } else if(layout==L::StereoStrip) {
    text("ENGINE RPM",10,32,180,14,accent());reading(Rpm,10,50,190,40);
    rule(214,34,1,64);text("SPEED",222,32,87,14,accent(),true);
    reading(Speed,221,52,88,30);text("km/h",222,91,87,14,0xB7C1C8,true);
    revBar(108);channels(146);rule(0,194,320,1);spectrum(194);
  } else {
    text("ENGINE SPEED",10,31,160,14);text("RPM x1000",220,31,90,14);
    revBar(47);reading(Rpm,10,91,196,46);text("RPM",85,138,46,14,accent(),true);
    rule(220,84,1,62);reading(Speed,229,91,80,38);text("km/h",238,134,63,14,accent(),true);
    channels(159);box(10,213,300,20,0x172126);
    text("SIMULATED READINGS",10,217,300,14,0xABB8C0,true);
  }
}
void advanced(design_catalog::Layout layout) {
  using L=design_catalog::Layout;
  if(layout==L::ApexDial) {
    dial(Rpm,102,121,87,9000);
    text("SPEED km/h",28,185,148,14,accent(),true);reading(Speed,55,204,94,26);
    cell(Coolant,"COOLANT",201,39,109);cell(Voltage,"VOLTAGE",201,87,109);
    cell(Throttle,"THROTTLE",201,135,109);
    text("ENGINE LOAD",201,189,109,14,0xB7C1C8,true);reading(Load,214,208,82,23);
  } else if(layout==L::TwinSweep) {
    dial(Rpm,80,110,70,9000);dial(Speed,240,110,70,180);channels(190);
  } else {
    text("ENGINE RPM x1000",11,32,220,14,accent());revBar(53,true);
    reading(Rpm,10,125,188,45);text("RPM",10,171,188,14,accent(),true);
    rule(205,122,1,58);reading(Speed,213,129,97,36);
    text("km/h",213,170,97,14,accent(),true);channels(190);
  }
}
void classicDial() {
  dial(Rpm,107,132,92,9000);
  reading(Speed,75,186,64,27,true);text("km/h",73,222,68,14,accent(),true);
  cell(Coolant,"COOLANT",216,57,99);cell(Voltage,"VOLTAGE",216,139,99);
}
void graph() {
  text("RPM",8,33,50,14,accent());reading(Rpm,62,31,111,29,true);
  rule(197,30,1,41);text("SPEED",209,32,100,14,accent());
  reading(Speed,215,49,64,20,true);text("km/h",277,53,40,14);
  rule(4,75,312,1);text("RPM x1000",35,80,140,14);
  history();text("60 seconds",208,184,100,14,0xB7C1C8);
  for(int i=0;i<7;++i) {
    char label[8];snprintf(label,sizeof(label),"%.1f",gauge_ui::state().rpmMax/1000.f*(6-i)/6);
    text(label,4,92+i*14,28,14,0xABB8C0);
  }
  rule(4,204,312,1);text("TPS",10,215,45,14);
  reading(Throttle,58,210,70,20,true);text("%",131,216,20,14);
  rule(156,210,1,28);text("COOL",171,215,62,14);
  reading(Coolant,240,210,50,20,true);text("C",296,216,20,14);
}
void overview() {
  cell(Rpm,"RPM",4,32,179);cell(Speed,"SPEED",189,32,126);
  cell(Coolant,"COOLANT",4,85,153);cell(Voltage,"VOLT",164,85,151);
  cell(Throttle,"THROTTLE",4,138,153);cell(Intake,"INTAKE",164,138,151);
  cell(Load,"LOAD",4,191,96);cell(Elapsed,"ELAPSED",108,191,106);
  box(222,191,93,43,0x10191F,210);rule(222,234,93,1);
  text("OIL TEMP",228,195,82,14,0xFFB21C);
  text("N/A",227,212,83,20,0xFFB21C,true);
}
void retro(design_catalog::Layout layout) {
  using L=design_catalog::Layout;
  const char* name=layout==L::MatrixSpeed?"DIGITAL MOTION":layout==L::AmberConsole?"DRIVE CONSOLE":"VELOCITY TRACK";
  text(name,40,33,240,14,accent(),true);
  text("VEHICLE SPEED",40,55,240,14,accent(),true);
  reading(Speed,24,79,272,75,true,accent());
  text("km/h",30,164,260,14,accent(),true);
  rule(25,77,16,1,accent());rule(25,77,1,16,accent());
  rule(279,77,16,1,accent());rule(295,77,1,16,accent());
  rule(25,148,1,16,accent());rule(25,164,16,1,accent());
  rule(295,148,1,16,accent());rule(279,164,16,1,accent());
  if(layout==L::AmberConsole)for(int i=0;i<24;++i)rule(i*14,47,1,i%4?4:7,0x57614B);
  if(layout==L::VectorHud) {
    for(int i=0;i<5;++i)rule(5,181+i*3,310,1,0x1A333A);
    rule(8,117,10,1,accent());rule(13,112,1,10,accent());
    rule(302,117,10,1,accent());rule(307,112,1,10,accent());
  }
  revBar(191,false,30,false);
  text("RPM",12,218,40,14,accent());reading(Rpm,54,213,92,21,true,accent());
  reading(Coolant,190,213,44,21,true,accent());text("C",235,219,16,14,accent());
  reading(Voltage,252,213,48,21,true,accent());text("V",302,219,12,14,accent());
}
}
void build(design_catalog::Layout layout) {
  using L=design_catalog::Layout;
  switch(layout) {
    case L::Performance:performance();break;
    case L::RaceBar:case L::RoadFocus:case L::StereoStrip:motorsport(layout);break;
    case L::ApexDial:case L::RampTacho:case L::TwinSweep:advanced(layout);break;
    case L::Dial:classicDial();break;
    case L::History:graph();break;
    case L::Overview:overview();break;
    case L::MatrixSpeed:case L::AmberConsole:case L::VectorHud:retro(layout);break;
  }
}
}  // namespace dashboard_widgets
