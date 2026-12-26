#pragma once
void box(String s,int x,int y,int w,int h,bool active=false);
// Small self-contained games. BOOT button is not used during gameplay.
int game=0,score=0;uint32_t gameTick=0;bool gameOver=false;
int sx[70],sy[70],snakeLen=3,dir=1,foodX=7,foodY=5;
int paddle=100,ballX=130,ballY=90,vx=3,vy=2;
int memoryCard[8]={0,1,2,3,0,1,2,3};bool memoryOpen[8]={};int firstCard=-1,secondCard=-1,matched=0;uint32_t revealAt=0;
void startGame(int g){game=g;score=0;gameOver=false;gameTick=millis();snakeLen=3;dir=1;for(int i=0;i<3;i++){sx[i]=6-i;sy[i]=5;}foodX=11;foodY=7;paddle=100;ballX=130;ballY=90;vx=3;vy=2;firstCard=secondCard=-1;matched=0;for(int i=0;i<8;i++)memoryOpen[i]=false;for(int i=7;i>0;i--){int j=random(i+1);int a=memoryCard[i];memoryCard[i]=memoryCard[j];memoryCard[j]=a;}}
void drawGame(){
 int w=tft.width(),h=tft.height();tft.fillScreen(BG);tft.setTextColor(WHITE,BG);tft.drawString("<",8,5,2);tft.drawCentreString(game==1?"SNAKE":game==2?"PONG":"MEMORY",w/2,5,2);
 if(game==1){int cell=min((w-16)/16,(h-80)/10);int ox=(w-cell*16)/2,oy=30;tft.drawRect(ox-1,oy-1,cell*16+2,cell*10+2,ACCENT);for(int i=0;i<snakeLen;i++)tft.fillRoundRect(ox+sx[i]*cell+1,oy+sy[i]*cell+1,cell-2,cell-2,2,ACCENT);tft.fillCircle(ox+foodX*cell+cell/2,oy+foodY*cell+cell/2,cell/3,TFT_RED);box("<",8,h-40,55,35);box("^",w/2-26,h-40,52,35);box("v",w/2+31,h-40,52,35);box(">",w-63,h-40,55,35);}
 if(game==2){tft.drawRect(8,29,w-16,h-81,BORDER);tft.fillRect(paddle, h-62,55,6,ACCENT);tft.fillCircle(ballX,ballY,5,WHITE);box("< LEFT",8,h-43,w/2-12,38);box("RIGHT >",w/2+4,h-43,w/2-12,38);}
 if(game==3){int cw=(w-30)/4,ch=(h-72)/2;for(int i=0;i<8;i++){int x=7+(i%4)*(cw+5),y=36+(i/4)*(ch+5);box(memoryOpen[i]?String(memoryCard[i]+1):"?",x,y,cw,ch,matched==4);}}
 tft.setTextColor(ACCENT,BG);tft.drawRightString(String(score),w-8,6,2);
 if(gameOver){tft.fillRoundRect(30,h/2-22,w-60,45,8,PANEL);tft.setTextColor(WHITE,PANEL);tft.drawCentreString("GAME OVER - tap to restart",w/2,h/2-7,2);}
}
void gameTap(int x,int y){int w=tft.width(),h=tft.height();if(y<29){game=0;return;}if(gameOver){startGame(game);return;}
 if(game==1&&y>h-44){if(x<65&&dir!=1)dir=3;else if(x<w/2+26&&x>w/2-30&&dir!=2)dir=0;else if(x<w/2+90&&x>w/2+26&&dir!=0)dir=2;else if(x>w-65&&dir!=3)dir=1;}
 if(game==2&&y>h-48){paddle=constrain(paddle+(x<w/2?-24:24),9,w-65);}
 if(game==3&&y>=36){int cw=(w-30)/4,ch=(h-72)/2;int col=(x-7)/(cw+5),row=(y-36)/(ch+5),idx=row*4+col;if(col>=0&&col<4&&row>=0&&row<2&&idx<8&&!memoryOpen[idx]&&secondCard<0){memoryOpen[idx]=true;if(firstCard<0)firstCard=idx;else{secondCard=idx;revealAt=millis();}}}
}
void gameUpdate(){if(screen!=GAMES||!game||gameOver||idleScreen)return;uint32_t now=millis();if(game==1&&now-gameTick>270){gameTick=now;int nx=sx[0]+(dir==1?1:dir==3?-1:0),ny=sy[0]+(dir==2?1:dir==0?-1:0);if(nx<0||nx>=16||ny<0||ny>=10){gameOver=true;drawGame();return;}for(int i=0;i<snakeLen;i++)if(sx[i]==nx&&sy[i]==ny){gameOver=true;drawGame();return;}for(int i=snakeLen-1;i>0;i--){sx[i]=sx[i-1];sy[i]=sy[i-1];}sx[0]=nx;sy[0]=ny;if(nx==foodX&&ny==foodY){score++;if(snakeLen<69)snakeLen++;foodX=random(16);foodY=random(10);}drawGame();}
 if(game==2&&now-gameTick>35){gameTick=now;ballX+=vx;ballY+=vy;int w=tft.width(),h=tft.height();if(ballX<16||ballX>w-16)vx=-vx;if(ballY<38)vy=-vy;if(ballY>h-71&&ballX>=paddle&&ballX<=paddle+55){vy=-abs(vy);score++;}if(ballY>h-55)gameOver=true;drawGame();}
 if(game==3&&secondCard>=0&&now-revealAt>850){if(memoryCard[firstCard]==memoryCard[secondCard]){matched++;score++;}else{memoryOpen[firstCard]=false;memoryOpen[secondCard]=false;}firstCard=secondCard=-1;if(matched==4)gameOver=true;drawGame();}
}
