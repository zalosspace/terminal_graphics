#include <math.h>
#include <stdio.h>
#include <unistd.h>

int main() {

  // Workout
  // u1 + u2 + u3 = 1
  // | u3 = 1 - u1 - u2

  // p1 + p2 + p3 = p
  // | x1*u1 + x2*u2 + x3*u3 = x
  // | y1*u1 + y2*u2 + y3*u3 = y

  // | x1*u1 + x2*u2 + x3*(1 - u1 - u2) = x
  // | x1*u1 + x2*u2 + x3 - x3*u1 - x3*u2 = x
  // | y1*u1 + y2*u2 + y3 - y3*u1 - y3*u2 = y

  // | x1*u1 - x3*u1 + x2*u2 - x3*u2 = x - x3
  // | y1*u1 - y3*u1 + y2*u2 - y3*u2 = y - y3 

  // | u1(x1 - x3) + u2(x2 - x3) = (x - x3)
  // | u1(y1 - y3) + u2(y2 - y3) = (y - y3)

  // Matrix Form
  // A = (x1 - x3)  (x2 - x3) 
  //     (y1 - y3)  (y2 - y3) 
  // U = u1
  //     u2
  // B = (x - x3)
  //     (y - y3)

  // A*U = B
  // U = A^{-1}*B

  // A^{-1} = adj(A)/det(A)
  // det(A) = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3)  
  // adj(A) = (y2 - y3)  -(x2 - x3) 
  //         -(y1 - y3)   (x1 - x3)  

  // A^{-1} = (y2 - y3)/det(A)  -(x2 - x3)/det(A) 
  //         -(y1 - y3)/det(A)   (x1 - x3)/det(A)  

  // U = (y2 - y3)*(x - x3)/det(A) - (x2 - x3)*(y - y3)/det(A) 
  //    -(y1 - y3)*(x - x3)/det(A) + (x1 - x3)*(y - y3)/det(A)  

  // u1 =  (y2 - y3)*(x - x3)/det(A) - (x2 - x3)*(y - y3)/det(A) 
  // u2 = -(y1 - y3)*(x - x3)/det(A) + (x1 - x3)*(y - y3)/det(A)  
  // u3 = 1 - u1 - u2

  // ---------Viewport----------
  //
  //  (0,0)----(x/2,0)----(x,0)
  //    |         |         |
  //    |         |         |
  //    |     (x/2,y/2)     |
  //    |         |         |
  //    |         |         |
  //  (0,y)----(x/2,y)----(x,y)
  //
  // Triangle point coord
  //
  //       (0.5,0)
  //         /\
  //        /  \
  //       /    \
  //      /      \
  //     /        \
  //    /          \
  // (0,y)--------(x,y)

  int height=20;
  int width=40;

  int r1=255, g1=0, b1=0;
  int r2=0, g2=255, b2=0;
  int r3=0, g3=0, b3=255;

  // float x1=width*0.5,
  //       x2=width,
  //       x3=0,
  //       y1=0,
  //       y2=height,
  //       y3=height;

  float step = 2*M_PI/3;
  float angle=0.0;

  float cx = width*0.5;  // shift center Y
  float cy = height*0.5; // shift center X
  float radius = fminf(width, height)*0.5f;

  printf("\033[2J"); // clear the visible screen
  for(;;) {
    // width*0.5 or height*0.5 is the radius part
    float x1=cosf(angle + step*0) * width*0.5 + cx; 
    float x2=cosf(angle + step*1) * width*0.5 + cx;
    float x3=cosf(angle + step*2) * width*0.5 + cx;
    float y1=sinf(angle + step*0) * height*0.5 + cy;
    float y2=sinf(angle + step*1) * height*0.5 + cy;
    float y3=sinf(angle + step*2) * height*0.5 + cy;

    float detA = (x1 - x3)*(y2 - y3) - (x2 - x3)*(y1 - y3);

    printf("\033[H"); // beginning of terminal
    for(float y=0; y<height; ++y) {
      for(float x=0; x<width; ++x) {
        float u1 =  (y2 - y3)*(x - x3)/detA - (x2 - x3)*(y - y3)/detA;
        float u2 = -(y1 - y3)*(x - x3)/detA + (x1 - x3)*(y - y3)/detA;
        float u3 = 1 - u1 - u2;
        if (u1 >= 0 && u2 >= 0 && u3 >= 0) {
          int r = r1*u1 + r2*u2 + r3*u3;
          int g = g1*u1 + g2*u2 + g3*u3;
          int b = b1*u1 + b2*u2 + b3*u3;
          printf("\033[38;2;%d;%d;%dm█", r, g, b);
        }
        else {
          printf("*");
        }
      }
      printf("\n");
    }
    angle+=0.01;
    usleep(16*1000);
  }
  return 0;
}
