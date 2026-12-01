/* FLOOR 13 compact 5x7 bitmap font. ASCII uppercase, digits and basic punctuation. */
#ifndef FLOOR13_BITMAP_FONT_H
#define FLOOR13_BITMAP_FONT_H
#include <SDL.h>
static const unsigned char *f13_glyph(char c) {
#define G(name,a,b,c,d,e,f,g) static const unsigned char name[7]={a,b,c,d,e,f,g}
G(A,14,17,17,31,17,17,17); G(B,30,17,17,30,17,17,30); G(C,14,17,16,16,16,17,14);
G(D,30,17,17,17,17,17,30); G(E,31,16,16,30,16,16,31); G(F,31,16,16,30,16,16,16);
G(H,17,17,17,31,17,17,17); G(I,14,4,4,4,4,4,14); G(L,16,16,16,16,16,16,31);
G(M,17,27,21,21,17,17,17); G(N,17,25,21,19,17,17,17); G(O,14,17,17,17,17,17,14);
G(P,30,17,17,30,16,16,16); G(R,30,17,17,30,20,18,17); G(S,15,16,16,14,1,1,30);
G(T,31,4,4,4,4,4,4); G(U,17,17,17,17,17,17,14); G(V,17,17,17,17,17,10,4);
G(W,17,17,17,21,21,21,10); G(Y,17,17,10,4,4,4,4); G(Z,31,1,2,4,8,16,31);
G(ONE,4,12,4,4,4,4,14); G(THREE,30,1,1,14,1,1,30);
G(DASH,0,0,0,31,0,0,0); G(DOT,0,0,0,0,0,12,12); G(EX,4,4,4,4,4,0,4);
G(QMARK,14,17,1,2,4,0,4); G(SPACE,0,0,0,0,0,0,0);
#undef G
switch(c) {
case 'A': return A; case 'B': return B; case 'C': return C; case 'D': return D; case 'E': return E; case 'F': return F;
case 'H': return H; case 'I': return I; case 'L': return L; case 'M': return M; case 'N': return N; case 'O': return O;
case 'P': return P; case 'R': return R; case 'S': return S; case 'T': return T; case 'U': return U; case 'V': return V;
case 'W': return W; case 'Y': return Y; case 'Z': return Z; case '1': return ONE; case '3': return THREE;
case '-': return DASH; case '.': return DOT; case '!': return EX; case '?': return QMARK; default: return SPACE;
}
#undef A
}
static void bitmap_text(SDL_Renderer *r,int x,int y,int scale,const char *s) {
  if(scale<1)scale=1;
  for(;*s;s++,x+=6*scale) {
    const unsigned char *g=f13_glyph(*s);
    for(int row=0;row<7;row++) for(int col=0;col<5;col++)
      if(g[row] & (1<<(4-col))) { SDL_Rect p={x+col*scale,y+row*scale,scale,scale}; SDL_RenderFillRect(r,&p); }
  }
}
#endif
