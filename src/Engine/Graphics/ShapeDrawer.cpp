#include "Engine/Graphics/ShapeDrawer.hpp"

#include "Engine/Graphics/Sdl.hpp"

void shape_drawer::draw_recti(const Recti& rect, const Color& color)
{
    const SDL_Rect sdl_rect = { rect.x, rect.y, rect.w, rect.h };
    SDL_SetRenderDrawColor(sdl::g_renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(sdl::g_renderer, &sdl_rect);
}