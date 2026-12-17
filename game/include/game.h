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
enum class GameState
{
	noGame,
	vsFriend,
	vsBot
};
#pragma endregion

#pragma region myStructs

struct Cell
{
	int row;
	int col;
	CellOccupator pieceType;
	bool isWhite;
};

#pragma endregion

#pragma region myVariables
const int g_Rows{ 8 };
const int g_Cols{ 8 };
Cell g_ChessBoard[g_Rows][g_Cols]{};

const Color4f g_StandardWhiteColor{ 0.9f,0.8f,0.8f,1.f };
const Color4f g_StandardDarkColor{ 0.3f,0.6f,0.3f,1.f };
const Color4f g_MenuGreyColor{ 0.2f,0.2f,0.2f,1.f };
const Color4f g_MenuBackgroundColor{ 0.1f,0.3f,0.1f,1.f };
const Color4f g_MenuButtonColor{ 0.5f, 0.8f, 0.5f, 1.f };
const Color4f g_TextColor{ 0.9f,0.9f,0.9f,1.f };
const Color4f g_HighlightedColor{ 0.8f,0.8f,0.2f,0.9f };

const float g_MenuButtonWidth{ 400.f };
const float g_MenuButtonHeight{ 100.f };
const float g_MenuButtonYOffset{ 150.f };
const Rectf g_FriendButtonRect{
	g_WindowWidth / 2 - g_MenuButtonWidth / 2,
	g_WindowHeight / 2 - g_MenuButtonYOffset,
	g_MenuButtonWidth,
	g_MenuButtonHeight 
};
const Rectf g_BotButtonRect{
	g_WindowWidth / 2 - g_MenuButtonWidth / 2,
	g_WindowHeight / 2 + g_MenuButtonYOffset - g_MenuButtonHeight,
	g_MenuButtonWidth,
	g_MenuButtonHeight 
};

const int g_TextSize{ 50 };
utils::Texture g_VSFriendText{};
utils::Texture g_VSBotText{};
utils::Texture g_ChessPiece{};

const float g_PieceSpriteSizeOffset{ 0.95f };

GameState g_GameState{ GameState::noGame };
Cell g_SelectedCell{};
bool g_IsWhiteTurn{};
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
void InitNewGame();
void InitTextures();
void InitBoard();
void DrawMenu();
void DrawVSFriendButton();
void DrawVSBotButton();
void DrawBoard();
void DrawPieces();
void DeleteTextures();
void TestCellCoordinate(const SDL_MouseButtonEvent& e);
void IsMenuButtonClicked(const SDL_MouseButtonEvent& e);
void IsCellClicked(const SDL_MouseButtonEvent& e);
void DrawSelectedCell();
void IsKingInCheck(); // all functions from here need to still be added
void IsPiecePinned();
void IsValidPawnMove();
void IsValidBishopMove();
void IsValidRookMove();
void IsValidKnightMove();
void IsValidQueenMove();
void IsValidKingMove();
void DrawMoveDot();
void DrawCaptureRing();
#pragma endregion
