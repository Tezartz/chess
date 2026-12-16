#pragma once

#include "engine/pch.h"

#pragma region gameInformation

std::string g_WindowTitle{ "Chess" };
float g_WindowWidth{ 800.f };
float g_WindowHeight{ 800.f };
#pragma endregion gameInformation

#pragma region myEnums
enum class CellOccupator
{
	empty,
	king,
	queen,
	bishop,
	knight,
	rook,
	pawn
};
#pragma endregion

#pragma region myStructs

struct Cell
{
	int row;
	int col;
	CellOccupator pieceType;
	bool isWhite;
	bool isSelected;
};

#pragma endregion

#pragma region myVariables
const int g_Rows{ 8 };
const int g_Cols{ 8 };
Cell g_ChessBoard[g_Rows][g_Cols]{};

const Color4f g_StandardWhiteColor{ 0.9f,0.8f,0.8f,1.f };
const Color4f g_StandardDarkColor{ 0.3f,0.6f,0.3f,1.f };

utils::Texture g_ChessPiece{};
const float g_PieceSpriteSizeOffset{ 0.95f };
#pragma endregion

#pragma region gameFunctions
void Start();
void Draw();
void Update(float elapsedSec);
void End();
#pragma endregion gameFunctions

#pragma region inputHandling
void OnKeyDownEvent(SDL_Keycode key);
void OnKeyUpEvent(SDL_Keycode key);
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e);
void OnMouseDownEvent(const SDL_MouseButtonEvent& e);
void OnMouseUpEvent(const SDL_MouseButtonEvent& e);
#pragma endregion inputHandling

#pragma region myFunctionDeclarations
void InitTextures();
void InitBoard();
void DrawBoard();
void DrawPieces();
void DeleteTextures();
void TestCellCoordinate(const SDL_MouseButtonEvent& e);
#pragma endregion
