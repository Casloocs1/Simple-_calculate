#include "raylib\include\raylib.h"
#include "win_effect.h"
#include "..\Algorithm\lib.h"
#include "..\Algorithm\data_structure.h"


//axis 
const float DISPLAY_GRID_X = 0;
const float DISPLAY_GRID_Y = 0;
const float NOTE_X = 24;
const float NOTE_Y = 20;

//Rectangle
Rectangle DISPLAY_GRID  = {DISPLAY_GRID_X, DISPLAY_GRID_Y, 1000, 800};
Rectangle NOTE         = {NOTE_X,NOTE_Y,1000-23*2,800-40};

//Roundness
const float GRID_ROUNDNESS  = (2*12.5)/800;
const float NOTE_ROUNDNESS   = (2*12.5)/757;

//COLOR
const Color CARET_COLOR     = {80, 80, 80, 255};
const Color RESULT_COLOR    = {124  ,58  ,237  ,255};
const Color SUB_COLOR       = {0  ,0  ,0  ,30 };
const Color DIGIT_COLOR	 	= {37 ,99 ,235,255};
const Color OPERATION_COLOR = {225,29 ,72  ,255};
const Color BOX_COLOR       = {161,161,170,255};
const Color CHAR_COLOR      = {63 ,63 ,70 ,255};

Color ChangeColor(char c){
	if (isdigit(c)||c=='.') return DIGIT_COLOR;
	else if (c=='+'||c=='*'||c=='/'||c=='-') return OPERATION_COLOR;
	else if (c=='('||c==')') return BOX_COLOR;
	else if (isalpha(c)) return CHAR_COLOR;
	return CHAR_COLOR;
}	

int main(){
	SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_WINDOW_TRANSPARENT|FLAG_MSAA_4X_HINT);//Hide title bar;
	
	InitWindow(1000,800, "Simple Calculator");
	
	SetWindowMinSize(400,320);
	SetTargetFPS(60);
	
	//title bar design
	int darkmode;
	int style;
	EnableTransparentTitleBar(GetWindowHandle(),darkmode=0,style=3);
	
	//string for text algorithm
	int row = 0;
	int col = 0;
	int line = 0;
	std::vector<std::string> text(1);
	text[0]="";
	std::vector<std::string> result(1);
	result[0]= "";
	
	//font
	Font FONT = LoadFont("C:/Windows/Fonts/consola.ttf");
	SetTextureFilter(FONT.texture,TEXTURE_FILTER_BILINEAR);
	Vector2 height = MeasureTextEx(FONT,"1\0",20,0.5);//height size
	//caret
	float caret_X=NOTE_X+40;
	float caret_Y=NOTE_Y+40+height.y*row;
	Rectangle caret = {caret_X,caret_Y,2,16};
	
	//max digit
	int max_digit = 7;
	
	//scroll
	int scroll_row = 0;
	
	while(!WindowShouldClose()){
		//Note resize
		if (IsWindowResized()){
			int currentWidth  = GetScreenWidth();
			int currentHeight = GetScreenHeight();
			NOTE.width = currentWidth>0 ? currentWidth-23*2:0;
			NOTE.height =currentHeight>0 ? currentHeight-40:0;
			max_digit = std::max(5.0,(7.0/900)*currentWidth);
		}
		
		
		BeginDrawing();
		
		ClearBackground(SUB_COLOR);//Background color

		DrawRectangleRounded(NOTE,NOTE_ROUNDNESS,0,WHITE);//draw note 
		
		// reset if out of range
		if (line<0) line = 0;
		else if (line>row) line = row;
		// reset if out of range
		if (col>0)  col  = 0;
		else if ((int)text[row-line].length()+col<0) col = -(int)text[row-line].length();
		
		char character = (char)GetCharPressed();//get input
		
		//caret moving
		if (IsKeyPressed(KEY_LEFT)||IsKeyPressedRepeat(KEY_LEFT)){
			if((int)text[row-line].length()+col > 0 )col--;
		}
		else if (IsKeyPressed(KEY_RIGHT)||IsKeyPressedRepeat(KEY_RIGHT)){
			if (col<0) col++;
		}
		else if (IsKeyPressed(KEY_UP)||IsKeyPressedRepeat(KEY_UP)){
			if (line<row) line++;
		}
		else if (IsKeyPressed(KEY_DOWN)||IsKeyPressedRepeat(KEY_DOWN)){
			if (line>0) line--;
		}
		
		if (col > 0) col = 0;
		else if ((int)text[row-line].length() + col < 0) col = -(int)text[row-line].length();// reset to avoid bug
		
		//text display
		float view_y = NOTE.y + 40.0f;
		float view_h = std::max(0.0f, NOTE.height - 80.0f);
		int max_visible = std::max(1, (int)(view_h / height.y));
		
		BeginScissorMode(NOTE.x,(int)view_y,(int)std::max(0.0f, NOTE.width - 150.0f), (int)view_h);
		
		//next line
		if (IsKeyPressed(KEY_ENTER)){
			int curr = row - line;
			int caret_post = (int)text[curr].length() + col;
			
			//split 2 side
			std::string right = text[curr].substr(caret_post);
			text[curr].erase(caret_post);
			
			text.insert(text.begin() + curr + 1, right); // add right side
			result.insert(result.begin() + curr + 1, "");// init right side result
			
			//left side
			if (!text[curr].empty()){
				Algorithm(text[curr], q, input_st);
				result[curr] = out(q, output_st, input_st);
			}//recalculate
			else{
				result[curr] = "";
			}
			
			//right side
			if (!text[curr+1].empty()){
				Algorithm(text[curr+1], q, input_st);
				result[curr+1] = out(q, output_st, input_st);
			}//recalculate
			else{
				result[curr+1] = "";
			}
			col=-right.length();
			row++;
		}
		
		//delete
		if(IsKeyPressed(KEY_BACKSPACE)||IsKeyPressedRepeat(KEY_BACKSPACE)){
			//init
			int caret_post =  (int)text[row-line].length() + col;
			int curr = row - line;
			//normal delete
			if (caret_post>0){
				//delete at caret position
				text[curr].erase(caret_post-1,1);
				//recalculate
				if (!text[curr].empty()){
					Algorithm(text[curr],q,input_st);
					result[curr]=out(q,output_st,input_st);
				}
				else{
					result[curr]="";
				}
			}
			//line delete
			else if (curr>0){
				//copy right side of caret
				std::string right = text[curr];
				text[curr-1]+=right;
				//delete line
				text.erase(text.begin() + curr);
				result.erase(result.begin() + curr);
				row--;
				if (line > row) line = row;
				//recalculate
				if(!text[curr-1].empty()){
					Algorithm(text[curr-1],q,input_st);
					result[curr-1] = out(q,output_st,input_st);
				}
				//empty
				else{
					result[curr-1]="";
				}
				col = -(int)right.length();
			}
		}	
		
		Vector2 offset_size = MeasureTextEx(FONT,text[row-line].c_str(),20,0.5);//size limit
		
		//insert
		if(character!=0){
			if (offset_size.x < NOTE.width-0.4*NOTE.width){
				int caret_post =  (int)text[row-line].length() + col;
				text[row-line].insert(caret_post,1,character);
				Algorithm(text[row-line],q,input_st);
				if (isdigit(character)||character=='('||character==')'||character=='.') result[row-line]=out(q,output_st,input_st);
				else if (character=='+'||character=='-'||character=='*'||character=='/') result[row-line]=out(q,output_st,input_st);
				
			}
		}
		int curr = row - line;
		int max_scroll_row = std::max(0, (row + 1) - max_visible);

		if (curr < scroll_row) scroll_row = curr;
		else if (curr >= scroll_row + max_visible) scroll_row = curr - max_visible + 1;

		if (scroll_row > max_scroll_row) scroll_row = max_scroll_row;
		if (scroll_row < 0) scroll_row = 0;

		
		//draw caret
		float dt = GetFrameTime();
		float dx = 1.0 - exp(dt*-17.50); //x jump speed
		float dy = 1.0 - exp(dt*-20.00); //y jump speed
		
		float target_x = NOTE_X+40+offset_size.x+col*(height.x+0.5f);
		float target_y = view_y + height.y * (curr - scroll_row);
		if (abs(target_x-caret.x)<0.1) caret.x = target_x;
		else 					  	   caret.x += (target_x-caret.x)*dx;
		if (abs(target_y-caret.y)<0.1) caret.y = target_y;
		else 					  	   caret.y += (target_y-caret.y)*dy;
		
		
		DrawRectangleRounded(caret,0.2,0,CARET_COLOR);//draw after delete or add to avoid frame delay
		
		//draw loop
		for (int i=0;i<=row;i++){
			Vector2 text_pos = {NOTE_X+40,view_y+height.y*(i-scroll_row)};
			
			
			for (int j = 0 ; j < text[i].length(); j++){
				char c = text[i][j];
				char temp[2] = {c,'\0'};
				DrawTextEx(FONT,temp,text_pos,20,0.5,ChangeColor(c));
				text_pos.x+=MeasureTextEx(FONT,temp,20,0.5).x+0.5f;
			}//color for each char
		}
		
		EndScissorMode();//limitation text
		BeginScissorMode((int)NOTE.x, (int)view_y, (int)std::max(0.0f, NOTE.width - 1.0f), (int)view_h);
		
		for (int i=0;i<=row;i++){
			Vector2 res_pos  = {0.92f*NOTE.width,view_y+height.y*(i-scroll_row)};
			if(result[i].length()<=max_digit) DrawTextEx(FONT,result[i].c_str(),res_pos,20,0.5,RESULT_COLOR);
			else{
				std::string subres = result[i].substr(0,max_digit-3)+"..."; 
				DrawTextEx(FONT,subres.c_str(),res_pos,20,0.5,RESULT_COLOR);	
			}//draw result
		}
		EndScissorMode();//limitation text
		//Vector2 mouse = GetMousePosition();
		//std::cout << mouse.x << " " << mouse.y << "\n";
		
		EndDrawing();

	}
	UnloadFont(FONT);
	CloseWindow();
}