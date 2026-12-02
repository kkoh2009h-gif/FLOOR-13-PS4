/*
 * FLOOR 13 - Corridor prototype v2 (SDL2)
 * Desktop/source prototype only. PS4 build/package is not yet validated.
 */
#include <SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "bitmap_font.h"

#define W 1280
#define H 720
#define STICK_DEADZONE 8000

/* Tiny generated sound effects: no external audio assets needed. */
static volatile float audio_freq = 0.0f;
static volatile int audio_samples_left = 0;
static float audio_phase = 0.0f;
static void trigger_sound(float frequency, int milliseconds) {
    audio_freq = frequency;
    audio_samples_left = (milliseconds * 44100) / 1000;
}
static void audio_callback(void *userdata, Uint8 *stream, int len) {
    (void)userdata;
    float *out = (float *)stream;
    int count = len / (int)sizeof(float);
    for(int i=0;i<count;i++) {
        if(audio_samples_left>0 && audio_freq>0.0f) {
            audio_phase += audio_freq / 44100.0f;
            if(audio_phase>=1.0f) audio_phase-=1.0f;
            out[i] = (audio_phase < 0.5f ? 0.10f : -0.10f);
            audio_samples_left--;
        } else out[i]=0.0f;
    }
}

static bool flashlight = true, door_open = false, show_note = false;
static float player_x = 0.0f, forward = 0.0f, look_y = 0.0f;
static bool scare_active = false;
static Uint32 scare_until = 0;
static float step_accumulator = 0.0f;
static bool title_screen = true, elevator_event_done = false;
static Uint32 elevator_event_until = 0;
static int event_shake = 0;
static float stamina = 1.0f;
static bool maintenance_room_open = false;
/* Stage 12: distant watcher reacts to light and player attention. */
static float watcher_distance = 0.92f;
static bool watcher_visible = false;
/* Stage 13: emergency chase sequence. */
static bool chase_active = false;
static Uint32 chase_until = 0;
static Uint32 chase_last_pulse = 0;
/* Stage 14: timed corridor blackout after closing the maintenance room. */
static bool blackout_active = false;
static Uint32 blackout_until = 0;
/* Stage 15: deceptive exit appears after blackout and vanishes when approached. */
static bool false_door_active = false;
static Uint32 false_door_until = 0;

static void rect(SDL_Renderer *r, int x, int y, int w, int h, int sx, int sy) {
    SDL_Rect q={x+sx,y+sy,w,h}; SDL_RenderFillRect(r,&q);
}
static void line(SDL_Renderer *r,int x1,int y1,int x2,int y2,int sx,int sy) {
    SDL_RenderDrawLine(r,x1+sx,y1+sy,x2+sx,y2+sy);
}
static void draw_corridor(SDL_Renderer *r, int sx, int sy, float f) {
    SDL_SetRenderDrawColor(r,8,8,13,255); SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r,16,16,22,255); rect(r,0,0,W,240,0,sy);
    SDL_SetRenderDrawColor(r,27,24,27,255); rect(r,0,430,W,290,0,sy);
    SDL_SetRenderDrawColor(r,35,32,38,255);
    SDL_Point left[]={{0,100+sy},{410+sx,245+sy},{410+sx,460+sy},{0,720+sy}};
    SDL_Point right[]={{1280,100+sy},{870+sx,245+sy},{870+sx,460+sy},{1280,720+sy}};
    SDL_RenderDrawLines(r,left,4); SDL_RenderDrawLines(r,right,4);
    SDL_SetRenderDrawColor(r,55,50,58,255);
    line(r,0,100,1280,100,0,sy); line(r,410,245,870,245,sx,sy); line(r,410,460,870,460,sx,sy);
    SDL_SetRenderDrawColor(r,flashlight?110:35,flashlight?105:30,flashlight?95:30,255);
    rect(r,610+sx/2,205+sy,60,14,0,0);
    /* The elevator and near door shift with player movement; forward motion enlarges them. */
    int liftScale=(int)(f*35.0f);
    SDL_Rect elevator={545+sx/2-liftScale,280+sy-liftScale,190+liftScale*2,180+liftScale*2};
    SDL_SetRenderDrawColor(r,20,20,25,255); SDL_RenderFillRect(r,&elevator);
    SDL_SetRenderDrawColor(r,65,62,70,255); SDL_RenderDrawRect(r,&elevator);
    line(r,elevator.x+elevator.w/2,elevator.y,elevator.x+elevator.w/2,elevator.y+elevator.h,0,0);
    int doorScale=(int)(f*45.0f);
    SDL_Rect door={840+sx,320+sy-doorScale,110+doorScale,250+doorScale};
    SDL_SetRenderDrawColor(r,door_open?28:62,door_open?25:48,door_open?32:43,255);
    SDL_RenderFillRect(r,&door);
    SDL_SetRenderDrawColor(r,95,85,70,255); SDL_RenderDrawRect(r,&door);
    SDL_SetRenderDrawColor(r,170,145,95,255); SDL_RenderDrawPoint(r,door.x+15,door.y+130);
    SDL_SetRenderDrawColor(r,0,0,0,85); rect(r,0,0,150,H,0,0); rect(r,1130,0,150,H,0,0);
    if(!flashlight){SDL_SetRenderDrawColor(r,0,0,0,125); rect(r,0,0,W,H,0,0);}
    if(scare_active && SDL_GetTicks()<scare_until) {
        SDL_SetRenderDrawColor(r,100,0,0,55); rect(r,0,0,W,H,0,0);
    } else scare_active=false;
}
static void draw_title(SDL_Renderer *r) {
    SDL_SetRenderDrawColor(r,0,0,0,255); SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r,38,34,40,255); SDL_Rect panel={220,130,840,460}; SDL_RenderFillRect(r,&panel);
    SDL_SetRenderDrawColor(r,100,88,82,255); SDL_RenderDrawRect(r,&panel);
    SDL_SetRenderDrawColor(r,210,195,175,255);
    bitmap_text(r,390,220,6,"FLOOR 13");
    bitmap_text(r,400,330,3,"THE FLOOR THAT DOES NOT EXIST");
    bitmap_text(r,420,435,3,"PRESS A TO START");
    SDL_SetRenderDrawColor(r,90,0,0,255); SDL_Rect glow={615,165,50,8}; SDL_RenderFillRect(r,&glow);
}

int main(int argc,char **argv) {
    (void)argc;(void)argv;
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_GAMECONTROLLER|SDL_INIT_EVENTS)!=0){fprintf(stderr,"SDL init failed: %s\n",SDL_GetError());return 1;}
    SDL_Window *win=SDL_CreateWindow("FLOOR 13 - Corridor Prototype v2",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_SHOWN);
    if(!win){SDL_Quit();return 2;}
    SDL_AudioSpec want={0},have={0};
    want.freq=44100; want.format=AUDIO_F32SYS; want.channels=1; want.samples=1024; want.callback=audio_callback;
    SDL_AudioDeviceID audio_device=SDL_OpenAudioDevice(NULL,0,&want,&have,0);
    if(audio_device) SDL_PauseAudioDevice(audio_device,0);
    SDL_Renderer *ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);
    if(!ren)ren=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
    if(!ren){SDL_DestroyWindow(win);SDL_Quit();return 3;}
    SDL_GameController *pad=NULL;
    for(int i=0;i<SDL_NumJoysticks();i++)if(SDL_IsGameController(i)){pad=SDL_GameControllerOpen(i);if(pad)break;}
    bool running=true; Uint32 last=SDL_GetTicks();
    while(running) {
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT)running=false;
            if(e.type==SDL_KEYDOWN&&!e.key.repeat){
                switch(e.key.keysym.sym){
                    case SDLK_ESCAPE:running=false;break;
                    case SDLK_f:flashlight=!flashlight;trigger_sound(720,65);break;
                    case SDLK_e:if(forward>0.35f){door_open=!door_open;trigger_sound(door_open?160:110,220);if(!door_open){scare_active=true;scare_until=SDL_GetTicks()+450;}}break;
                    case SDLK_n:if(forward>0.55f)show_note=!show_note;break;
                    case SDLK_q:if(forward>0.45f&&(player_x>0.65f||player_x<-0.65f)){bool was_open=maintenance_room_open;maintenance_room_open=!maintenance_room_open;show_note=false;trigger_sound(maintenance_room_open?180:120,180);if(was_open){blackout_active=true;blackout_until=SDL_GetTicks()+6500;trigger_sound(42,500);}}break;
                }
            }
            if(e.type==SDL_CONTROLLERBUTTONDOWN){
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_B)running=false;
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_A&&title_screen){title_screen=false;trigger_sound(260,100);}
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_X){flashlight=!flashlight;trigger_sound(720,65);}
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_A&&forward>0.35f){door_open=!door_open;trigger_sound(door_open?160:110,220);if(!door_open){scare_active=true;scare_until=SDL_GetTicks()+450;}}
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_Y&&forward>0.55f)show_note=!show_note;
                if(e.cbutton.button==SDL_CONTROLLER_BUTTON_DPAD_RIGHT&&forward>0.45f&&(player_x>0.65f||player_x<-0.65f)){bool was_open=maintenance_room_open;maintenance_room_open=!maintenance_room_open;show_note=false;trigger_sound(maintenance_room_open?180:120,180);if(was_open){blackout_active=true;blackout_until=SDL_GetTicks()+6500;trigger_sound(42,500);}}
            }
        }
        Uint32 now=SDL_GetTicks(); float dt=(float)(now-last)/1000.0f; last=now;
        if(title_screen){draw_title(ren);SDL_RenderPresent(ren);SDL_Delay(8);continue;}
        if(dt>0.05f)dt=0.05f;
        const Uint8 *keys=SDL_GetKeyboardState(NULL);
        float moveX=0,moveY=0,look=0;
        bool sprint_requested=(keys[SDL_SCANCODE_LSHIFT]||keys[SDL_SCANCODE_RSHIFT]);
        if(keys[SDL_SCANCODE_A]||keys[SDL_SCANCODE_LEFT])moveX-=1;
        if(keys[SDL_SCANCODE_D]||keys[SDL_SCANCODE_RIGHT])moveX+=1;
        if(keys[SDL_SCANCODE_W]||keys[SDL_SCANCODE_UP])moveY+=1;
        if(keys[SDL_SCANCODE_S]||keys[SDL_SCANCODE_DOWN])moveY-=1;
        if(pad){
            Sint16 lx=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTX),ly=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_LEFTY);
            Sint16 rx=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_RIGHTX),ry=SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_RIGHTY);
            if(abs(lx)>STICK_DEADZONE)moveX=(float)lx/32767.0f;
            if(abs(ly)>STICK_DEADZONE)moveY=-(float)ly/32767.0f;
            if(abs(rx)>STICK_DEADZONE)look+=(float)rx/32767.0f;
            if(SDL_GameControllerGetAxis(pad,SDL_CONTROLLER_AXIS_TRIGGERLEFT)>12000)sprint_requested=true;
            if(abs(ry)>STICK_DEADZONE)look_y+=(float)ry/32767.0f*dt*90.0f;
        }
        float speed_multiplier=1.0f;
        if(sprint_requested&&(moveX!=0.0f||moveY!=0.0f)&&stamina>0.02f){speed_multiplier=1.65f;stamina-=dt*0.38f;}
        else stamina+=dt*0.22f;
        if(stamina>1.0f)stamina=1.0f;if(stamina<0.0f)stamina=0.0f;
        player_x+=moveX*dt*1.5f*speed_multiplier; forward+=moveY*dt*0.8f*speed_multiplier;
        /* Stage 12: Watcher reacts to flashlight. Stage 13: crossing the threshold triggers a chase. */
        if(!maintenance_room_open&&!chase_active){
            if(!flashlight)watcher_distance-=dt*0.035f;
            else watcher_distance+=dt*0.055f;
        }
        if(!chase_active&&!maintenance_room_open&&watcher_distance<=0.32f){
            chase_active=true;
            chase_until=now+5200;
            chase_last_pulse=0;
            event_shake=12;
            trigger_sound(72,380);
        }
        if(chase_active){
            if(maintenance_room_open){
                chase_active=false;
                chase_until=0;
                watcher_distance=0.84f;
                event_shake=0;
                trigger_sound(180,240);
            } else {
                watcher_distance-=dt*0.11f;
                if(now>=chase_until){
                    chase_active=false;
                    scare_active=true;
                    scare_until=now+1200;
                    watcher_distance=0.88f;
                    forward=0.25f;
                    event_shake=0;
                    trigger_sound(48,800);
                } else if(now-chase_last_pulse>=900){
                    chase_last_pulse=now;
                    trigger_sound(58,180);
                }
            }
        }
        if(watcher_distance<0.24f)watcher_distance=0.24f;
        if(watcher_distance>0.98f)watcher_distance=0.98f;
        watcher_visible=(watcher_distance<0.76f)&&!maintenance_room_open;
        if(forward>=0.88f&&!elevator_event_done){
            elevator_event_done=true; elevator_event_until=now+1800; event_shake=18;
            trigger_sound(52,650); scare_active=true; scare_until=now+1800;
        }
        if(elevator_event_done&&now<elevator_event_until){
            if(event_shake>0)event_shake=(int)(18.0f*(float)(elevator_event_until-now)/1800.0f);
            door_open=true;
        } else if(elevator_event_done&&now>=elevator_event_until){
            door_open=false; event_shake=0; forward=0.38f; elevator_event_done=false;
        }
        if(moveX!=0.0f || moveY!=0.0f) {
            step_accumulator += dt;
            if(step_accumulator>0.42f){trigger_sound(95,45);step_accumulator=0.0f;}
        } else step_accumulator=0.0f;
        if(player_x>1.0f)player_x=1.0f;if(player_x<-1.0f)player_x=-1.0f;
        if(forward>1.0f)forward=1.0f;if(forward<0.0f)forward=0.0f;
        look_y+=look*dt*65.0f;
        if(look_y>40)look_y=40;if(look_y<-40)look_y=-40;
        int sx=(int)(player_x*140.0f),sy=(int)(look_y-player_x*18.0f);
        if(event_shake>0){sx+=(now%2?event_shake:-event_shake);sy+=(now%3?event_shake/2:-event_shake/2);}
        draw_corridor(ren,sx,sy,forward);
        /* Stage 12: watcher silhouette at the vanishing point; size follows its distance. */
        if(watcher_visible){
            int scale=(int)((0.78f-watcher_distance)*230.0f)+18;
            int wx=640+sx/5, wy=270+sy/3;
            SDL_SetRenderDrawColor(ren,2,2,4,255);
            SDL_Rect head={wx-scale/3,wy-scale/2,scale*2/3,scale*2/3}; SDL_RenderFillRect(ren,&head);
            SDL_Rect body={wx-scale/2,wy+scale/4,scale,scale*2}; SDL_RenderFillRect(ren,&body);
            SDL_Rect armL={wx-scale,wy+scale/3,scale/3,scale*2},armR={wx+scale/2,wy+scale/3,scale/3,scale*2}; SDL_RenderFillRect(ren,&armL);SDL_RenderFillRect(ren,&armR);
            SDL_SetRenderDrawColor(ren,110,0,0,255); SDL_Rect eyes={wx-scale/6,wy-scale/5,scale/3,3};SDL_RenderFillRect(ren,&eyes);
        }
        /* Stage 13: pursuit alarm overlay; entering maintenance cancels the chase. */
        if(chase_active&&!maintenance_room_open){
            if((now/180)%2==0){
                SDL_SetRenderDrawColor(ren,65,0,0,55);
                SDL_Rect chase_flash={0,0,W,H};SDL_RenderFillRect(ren,&chase_flash);
            }
            SDL_SetRenderDrawColor(ren,185,18,12,255);
            bitmap_text(ren,455,82,4,"RUN - HIDE");
            if((now/120)%2==0){SDL_Rect pulse={0,0,W,H};SDL_SetRenderDrawColor(ren,0,0,0,100);SDL_RenderFillRect(ren,&pulse);}
        }
        /* Stage 11: service door, hazard stripe, flickering lamp. */
        SDL_SetRenderDrawColor(ren,45,38,35,255); SDL_Rect service_door={85+sx/3,300+sy,105,230}; SDL_RenderFillRect(ren,&service_door);
        SDL_SetRenderDrawColor(ren,95,78,62,255); SDL_RenderDrawRect(ren,&service_door);
        SDL_SetRenderDrawColor(ren,160,120,55,255); SDL_Rect stripe={service_door.x+8,service_door.y+180,89,9}; SDL_RenderFillRect(ren,&stripe);
        if((now/170)%7!=0){SDL_SetRenderDrawColor(ren,145,118,70,255);SDL_Rect lamp={service_door.x+34,service_door.y-20,38,10};SDL_RenderFillRect(ren,&lamp);}
        if(maintenance_room_open){
            SDL_SetRenderDrawColor(ren,8,8,10,255); SDL_Rect room={100,85,1080,550}; SDL_RenderFillRect(ren,&room);
            SDL_SetRenderDrawColor(ren,65,58,52,255); SDL_RenderDrawRect(ren,&room);
            SDL_SetRenderDrawColor(ren,38,34,32,255); SDL_Rect cabinet={180,200,260,310}; SDL_RenderFillRect(ren,&cabinet);
            SDL_SetRenderDrawColor(ren,100,86,68,255); SDL_RenderDrawRect(ren,&cabinet);
            SDL_Rect shelf1={190,230,240,10},shelf2={190,340,240,10},shelf3={190,450,240,10}; SDL_RenderFillRect(ren,&shelf1);SDL_RenderFillRect(ren,&shelf2);SDL_RenderFillRect(ren,&shelf3);
            SDL_SetRenderDrawColor(ren,48,42,40,255); SDL_Rect table={610,360,360,24};SDL_RenderFillRect(ren,&table);SDL_Rect leg1={630,384,14,130},leg2={936,384,14,130};SDL_RenderFillRect(ren,&leg1);SDL_RenderFillRect(ren,&leg2);
            SDL_SetRenderDrawColor(ren,175,155,125,255); bitmap_text(ren,500,125,4,"MAINTENANCE ROOM"); bitmap_text(ren,500,570,3,"Q TO CLOSE");
        }
        /* Stage 14: timed blackout; flashlight beam becomes the only visual guide. */
        if(blackout_active){
            if(now>=blackout_until)blackout_active=false;
            else {
                SDL_SetRenderDrawColor(ren,0,0,0,220);SDL_Rect darkness={0,0,W,H};SDL_RenderFillRect(ren,&darkness);
                if(flashlight){
                    int beam_x=640+sx/2, beam_y=360+sy/2;
                    SDL_SetRenderDrawColor(ren,105,92,70,35);SDL_Rect beam_wide={beam_x-230,beam_y-220,460,560};SDL_RenderFillRect(ren,&beam_wide);
                    SDL_SetRenderDrawColor(ren,145,130,100,45);SDL_Rect beam_mid={beam_x-130,beam_y-130,260,380};SDL_RenderFillRect(ren,&beam_mid);
                    SDL_SetRenderDrawColor(ren,190,175,145,60);SDL_Rect beam_core={beam_x-65,beam_y-75,130,230};SDL_RenderFillRect(ren,&beam_core);
                }
                if((now/250)%4==0){SDL_SetRenderDrawColor(ren,90,0,0,28);SDL_Rect flicker={0,0,W,H};SDL_RenderFillRect(ren,&flicker);}
                SDL_SetRenderDrawColor(ren,165,145,120,255);bitmap_text(ren,475,90,3,"POWER FAILURE");
            }
        }
        /* Stage 15: the false exit appears when the blackout ends. */
        if(!blackout_active&&blackout_until>0&&now>=blackout_until&&!false_door_active&&false_door_until==0){
            false_door_active=true;
            false_door_until=now+12000;
            trigger_sound(330,160);
        }
        if(false_door_active){
            if(now>=false_door_until){
                false_door_active=false;
            } else if(forward>=0.72f){
                false_door_active=false;
                forward=0.24f;
                watcher_distance=0.48f;
                scare_active=true;
                scare_until=now+1400;
                event_shake=14;
                trigger_sound(46,700);
            }
        }
        /* Stage 15: misleading door frame and exit sign in the corridor. */
        if(false_door_active&&!maintenance_room_open){
            int fd_scale=(int)(forward*50.0f);
            SDL_Rect false_frame={340+sx/2-fd_scale,260+sy-fd_scale,190+fd_scale*2,300+fd_scale*2};
            SDL_SetRenderDrawColor(ren,48,42,38,255);SDL_RenderFillRect(ren,&false_frame);
            SDL_SetRenderDrawColor(ren,150,118,86,255);SDL_RenderDrawRect(ren,&false_frame);
            SDL_Rect false_panel={false_frame.x+false_frame.w/5,false_frame.y+false_frame.h/8,false_frame.w*3/5,false_frame.h*3/4};
            SDL_SetRenderDrawColor(ren,9,9,12,255);SDL_RenderFillRect(ren,&false_panel);
            SDL_SetRenderDrawColor(ren,95,8,8,255);SDL_Rect exit_glow={false_frame.x+false_frame.w/4,false_frame.y-24,false_frame.w/2,12};SDL_RenderFillRect(ren,&exit_glow);
            SDL_SetRenderDrawColor(ren,180,25,18,255);bitmap_text(ren,false_frame.x+false_frame.w/3,false_frame.y-44,2,"EXIT");
        }
        /* Minimal stamina HUD: framed bar and fill, visible without extra font glyphs. */
        SDL_SetRenderDrawColor(ren,35,30,32,255); SDL_Rect stamina_frame={48,52,206,22}; SDL_RenderFillRect(ren,&stamina_frame);
        SDL_SetRenderDrawColor(ren,125,112,92,255); SDL_RenderDrawRect(ren,&stamina_frame);
        SDL_SetRenderDrawColor(ren,stamina<0.22f?150:95,stamina<0.22f?25:115,stamina<0.22f?20:90,255);
        SDL_Rect stamina_fill={52,56,(int)(198.0f*stamina),14}; SDL_RenderFillRect(ren,&stamina_fill);
        if(show_note){
            SDL_Rect note={390,245,500,215};
            SDL_SetRenderDrawColor(ren,18,16,18,240);SDL_RenderFillRect(ren,&note);
            SDL_SetRenderDrawColor(ren,170,160,140,255);SDL_RenderDrawRect(ren,&note);
            SDL_Rect l1={430,290,390,4},l2={430,325,300,4},l3={430,360,340,4},l4={430,395,220,4};
            SDL_SetRenderDrawColor(ren,180,175,160,255);SDL_RenderFillRect(ren,&l1);SDL_RenderFillRect(ren,&l2);SDL_RenderFillRect(ren,&l3);SDL_RenderFillRect(ren,&l4);
            SDL_SetRenderDrawColor(ren,205,190,165,255);
            bitmap_text(ren,430,270,2,"FLOOR 13 - NOTE");
            bitmap_text(ren,430,430,2,"DO NOT USE THE ELEVATOR");
            bitmap_text(ren,430,458,2,"IT NEVER STOPS AT 13");
        }
        if(elevator_event_until>now){SDL_SetRenderDrawColor(ren,120,0,0,90);SDL_Rect flash={0,0,W,H};SDL_RenderFillRect(ren,&flash);bitmap_text(ren,475,80,4,"DO NOT ENTER");}
        SDL_RenderPresent(ren);
        if(dt<0.016f)SDL_Delay(1);
    }
    if(pad)SDL_GameControllerClose(pad);if(audio_device)SDL_CloseAudioDevice(audio_device);SDL_DestroyRenderer(ren);SDL_DestroyWindow(win);SDL_Quit();return 0;
}
