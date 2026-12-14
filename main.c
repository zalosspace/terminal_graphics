#include <stdio.h>
#include <unistd.h>
#include <math.h>

int main() {
  // u1 + u2 + u3 = 1
  // | p1 + p2 + p3 = p
  // | x1*u1 + x2*u2 + x3*u3= x 
  // | y1*u1 + y2*u2 + y3*u3= y 

  // u3 = 1 - u1 - u2 
  // x1*u1 - x3*u1 + x2*u2 - x3*u2 = x - x3 
  // y1*u1 - y3*u1 + y2*u2 - y3*u2 = y - y3 

  // u1(x1 - x3) + u2(x2 - x3) = (x - x3)
  // u1(y1 - y3) + u2(y2 - y3) = (y - y3)

  // Matrix Form
  // A = (x1 - x3) (x2 - x3)
  //     (y1 - y3) (y2 - y3)
  // U = u1
  //     u2
  // B = (x - x3)
  //     (y - y3)
  // A*U = B
  // U = A^{-1}*B

  // A^{-1} = adjA/detA
  // detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3)
  // adjA = (y2 - y3) -(x2 - x3)
  //       -(y1 - y3)  (x1 - x3) 

  // A^{-1} = (y2 - y3)/detA -(x2 - x3)/detA
  //         -(y1 - y3)/detA  (x1 - x3)/detA 

  // U = (y2 - y3)/detA*(x - x3) - (x2 - x3)*(y1 - y3)/detA
  //    -(y1 - y3)*(x1 - x3) /detA + (x1 - x3)*(y1 - y3)/detA
  //
  // u1 = (y2 - y3)/detA*(x - x3) - (x2 - x3)*(y1 - y3)/detA
  // u2 = -(y1 - y3)*(x1 - x3) /detA + (x1 - x3)*(y1 - y3)/detA
  // u3 = 1 - u1 - u2

  int height = 20;
  int width = 40;
  int r1 = 255, g1 = 0, b1 = 0;
  int r2 = 0, g2 = 255, b2 = 0;
  int r3 = 0, g3 = 0, b3 = 255;

  float step = 2*M_PI/3;
  float angle = 0.0;

  for(;;) {
    // float x1 = 0.5;
    // float y1 = height - 0.5;
    // float x2 = width - 0.5 ;
    // float y2 = height - 0.5 ;
    // float x3 = width*0.5;
    // float y3 = 0.5;
    float x1 = cosf(angle + step*0)*width *0.5 + width*0.5;
    float y1 = sinf(angle + step*0)*height*0.5 + height*0.5;
    float x2 = cosf(angle + step*1)*width *0.5 + width*0.5;
    float y2 = sinf(angle + step*1)*height*0.5 + height*0.5;
    float x3 = cosf(angle + step*2)*width *0.5 + width*0.5;
    float y3 = sinf(angle + step*2)*height*0.5 + height*0.5;
    for (float y=0; y<height; y++) {
      for (float x=0; x<width; x++) {
        float detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3);
        float u1 = (y2 - y3)*(x - x3)/detA - (x2 - x3)*(y - y3)/detA;
        float u2 = (x1 - x3)*(y - y3)/detA - (y1 - y3)*(x - x3)/detA;
        float u3 = 1 - u1 - u2;

        // point check
        if (!(0 <= u1 && u1 <= 1.0 && 0 <= u2 && u2 <= 1.0 && 0 <= u3 && u3 <= 1.0)) {
          printf(" ");
          continue;
        }
        int r = u1*r1 + u2*r2 + u3*r3;
        int g = u1*g1 + u2*g2 + u3*g3;
        int b = u1*b1 + u2*b2 + u3*b3;
        printf("\033[38;2;%d;%d;%dm█", r, g, b);
      }
      printf("\n");
    }
    printf("\033[%dA", height);
    printf("\033[%dD", width);
    printf("\033[0m");

    angle += 0.01;
    usleep(16*1000);
  }

  return 0;
}
