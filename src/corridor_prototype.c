/*
 * FLOOR 13 - Corridor prototype (SDL2)
 * Portable SDL2 source; not yet wired into the PS4 packaging/build system.
 */
#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define W 1280
#define H 720

static bool flashlight = true;
static bool door_open = false;
static bool show_note = false;
static float player_x = 0.0f;
static float player_y = 0.0f;

static void draw_corridor(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r, 8, 8, 13, 255); SDL_RenderClear(r);
    SDL_Rect ceiling = {0,0,W,240};
    SDL_SetRenderDrawColor(r,16,16,22,255); SDL_RenderFillRect(r,&ceiling);
    SDL_Rect floor = {0,430,W,290};
    SDL_SetRenderDrawColor(r,27,24,27,255); SDL_RenderFillRect(r,&floor);

    /* Perspective walls */
    SDL_Point left[]={{0,100},{410,245},{410,460},{0,720}};
    SDL_Point right[]={{1280,100},{870,245},{870,460},{1280,720}};
    SDL_SetRenderDrawColor(r,35,32,38,255);
    SDL_RenderDrawLines(r,left,4); SDL_RenderDrawLines(r,right,4);
    SDL_SetRenderDrawColor(r,55,50,58,255);
    SDL_RenderDrawLine(r,0,100,1280,100);
    SDL_RenderDrawLine(r,410,245,870,245);
    SDL_RenderDrawLine(r,410,460,870,460);

    /* vanishing point light */
    SDL_Rect lamp={610,205,60,14};
    SDL_SetRenderDrawColor(r,flashlight?110:35,flashlight?105:30,flashlight?95:30,255);
    SDL_RenderFillRect(r,&lamp);

    /* distant elevator */
    SDL_Rect elevator={545,280,190,180};
    SDL_SetRenderDrawColor(r,20,20,25,255); SDL_RenderFillRect(r,&elevator);
    SDL_SetRenderDrawColor(r,65,62,70,255); SDL_RenderDrawRect(r,&elevator);
    SDL_RenderDrawLine(r,640,280,640,460);

    /* nearer apartment door */
    SDL_Rect door={840,320,110,250};
    SDL_SetRenderDrawColor(r,door_open?28:62,door_open?25:48,door_open?32:43,255);
    SDL_RenderFillRect(r,&door);
    SDL_SetRenderDrawColor(r,95,85,70,255); SDL_RenderDrawRect(r,&door);
    SDL_SetRenderDrawColor(r,170,145,95,255);
    SDL_RenderDrawPoint(r,door.x+15,door.y+130);

    /* subtle vignette-like side bands */
    SDL_Rect shadeL={0,0,150,H}, shadeR={1130,0,150,H};
    SDL_SetRenderDrawColor(r,0,0,0,90);
    SDL_RenderFillRect(r,&shadeL); SDL_RenderFillRect(r,&shadeR);
    if (!flashlight) {
        SDL_Rect dark={0,0,W,H};
        SDL_SetRenderDrawColor(r,0,0,0,115);
        SDL_RenderFillRect(r,&dark);
    }
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|SDL_INIT_EVENTS) != 0) {
        fprintf(stderr,"SDL init failed: %s\n",SDL_GetError()); return 1;
    }
    SDL_Window *win=SDL_CreateWindow("FLOOR 13 - Corridor Prototype",
        SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_SHOWN);
    if (!win) { SDL_Quit(); return 2; }
    SDL_Renderer *ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);
    if (!ren) ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
    if (!ren) { SDL_DestroyWindow(win); SDL_Quit(); return 3; }

    SDL_GameController *pad=NULL;
    for (int i=0;i<SDL_NumJoysticks();i++) if (SDL_IsGameController(i)) { pad=SDL_GameControllerOpen(i); if(pad) break; }
    bool running=true;
    Uint32 last=SDL_GetTicks();
    while(running) {
        SDL_Event e;
        while(SDL_PollEvent(&e)) {
            if(e.type==SDL_QUIT) running=false;
            if(e.type==SDL_KEYDOWN && !e.key.repeat) {
                switch(e.key.keysym.sym) {
                    case SDLK_ESCAPE: running=false; break;
                    case SDLK_f: flashlight=!flashlight; break;
                    case SDLK_e: door_open=!door_open; break;
                    case SDLK_n: show_note=!show_note; break;
                }
            }
            if(e.type==SDL_CONTROLLERBUTTONDOWN) {
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_B) running=false;
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_X) flashlight=!flashlight;
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_A) door_open=!door_open;
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_Y) show_note=!show_note;
            }
        }
        const Uint8 *keys=SDL_GetKeyboardState(NULL);
        if(keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP]) player_y-=0.03f;
        if(keys[SDL_SCANCODE_S]||keys[SDL_SCANCODE_DOWN]) player_y+=0.03f;
        if(keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT]) player_x-=0.03f;
        if(keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT]) player_x+=0.03f;
        if(pad) {
            Sint16 lx=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX);
            Sint16 ly=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTY);
            if(abs(lx)>8000) player_x+=(float)lx/32767.0f*0.025f;
            if(abs(ly)>8000) player_y+=(float)ly/32767.0f*0.025f;
        }
        if(player_x>1.0f) player_x=1.0f; if(player_x<-1.0f) player_x=-1.0f;
        if(player_y>1.0f) player_y=1.0f; if(player_y<-1.0f) player_y=-1.0f;
        draw_corridor(ren);
        /* Player offset shifts the corridor view for a basic movement illusion */
        SDL_RenderSetViewport(ren,NULL);
        SDL_SetRenderDrawColor(ren,130,115,100,255);
        SDL_Rect crosshair={W/2+(int)(player_x*18)-2,H/2+(int)(player_y*18)-2,4,4};
        SDL_RenderFillRect(ren,&crosshair);
        if(show_note) {
            SDL_Rect note={390,245,500,210};
            SDL_SetRenderDrawColor(ren,20,18,20,235); SDL_RenderFillRect(ren,&note);
            SDL_SetRenderDrawColor(ren,170,160,140,255); SDL_RenderDrawRect(ren,&note);
            /* Note text will be added after a font dependency is selected. */
            SDL_Rect line1={430,290,390,4}, line2={430,325,300,4}, line3={430,360,340,4};
            SDL_SetRenderDrawColor(ren,180,175,160,255);
            SDL_RenderFillRect(ren,&line1); SDL_RenderFillRect(ren,&line2); SDL_RenderFillRect(ren,&line3);
        }
        SDL_RenderPresent(ren);
        Uint32 now=SDL_GetTicks(); Uint32 elapsed=now-last; last=now;
        if(elapsed<16) SDL_Delay(16-elapsed);
    }
    if(pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(ren); SDL_DestroyWindow(win); SDL_Quit();
    return 0;
}
