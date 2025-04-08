#ifndef PROJECT_CONSTANTS_HPP
#define PROJECT_CONSTANTS_HPP

#define macro_str(s) #s
#define macro_xstr(s) macro_str(s)
#define RES_PATH std::string(macro_xstr(DEF_RES_PATH))
#define FONT_PATH (RES_PATH + "/fonts/PixelifySans-regular.ttf")
#define HEX_TILE_PATH (RES_PATH + "/imgs/SpriteSheet.png")
#define HEX_MAP1_PATH (RES_PATH + "/maps/map01.map")

#endif // PROJECT_CONSTANTS_HPP