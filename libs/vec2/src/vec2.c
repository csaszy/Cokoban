#include "vec2.h"

i32Vec2 i32vec2_create(int x, int y){
	return (i32Vec2){x, y};
}

i32Vec2 i32vec2_add(i32Vec2 v1, i32Vec2 v2){
	return (i32Vec2){v1.x + v2.x, v1.y + v2.y};
}

i32Vec2 i32vec2_sub(i32Vec2 v1, i32Vec2 v2){
	return (i32Vec2){v1.x - v2.x, v1.y - v2.y};
}