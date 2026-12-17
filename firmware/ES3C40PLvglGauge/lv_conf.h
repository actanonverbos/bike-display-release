#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_RGB565
#define LV_USE_LOG 0
#define LV_USE_OS LV_OS_NONE
#define LV_MEM_SIZE (128U * 1024U)
// Leave transfer/render headroom around a 30 Hz instrument presentation target.
#define LV_DEF_REFR_PERIOD 25

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_32 1
#define LV_FONT_MONTSERRAT_40 1
#define LV_FONT_MONTSERRAT_48 1

#endif
