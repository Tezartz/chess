#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitTextures();
	InitBoard();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(); // Clear the background with a default color
	DrawBoard();
	DrawPieces();
}

// Handle gameplay, movement and collisions here.
void Update(float elapsedSec)
{
}

// Delete textures and free other resources here.
void End()
{
	DeleteTextures();
}

#pragma endregion gameFunctions

#pragma region inputHandling

// Called once when a key is pressed.
void OnKeyDownEvent(SDL_Keycode key)
{
}

// Called once when a key is released.
void OnKeyUpEvent(SDL_Keycode key)
{
}

// Called whenever the mouse moves.
void OnMouseMotionEvent(const SDL_MouseMotionEvent& e)
{
}

// Called once when a mouse button is pressed.
void OnMouseDownEvent(const SDL_MouseButtonEvent& e)
{
}

// Called once when a mouse button is released.
void OnMouseUpEvent(const SDL_MouseButtonEvent& e)
{
	TestCellCoordinate(e);
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions
void InitTextures()
{
	if (!TextureFromFile("Sprites/pieceSprites.png", g_ChessPiece))
	{
		std::cout << "Error loading pieceSprites\n";
	}
}
void InitBoard()
{
	for (int row{ 1 }; row <= 8; ++row)
	{
		for (int col{ 1 }; col <= 8; ++col)
		{
			g_ChessBoard[row - 1][col - 1].row = row;
			g_ChessBoard[row - 1][col - 1].col = col;

			if (row < 3)
			{
				g_ChessBoard[row - 1][col - 1].isWhite = true;
			}
		}
	}
	
	for (int i{ 0 }; i < g_Cols; ++i)
	{
		g_ChessBoard[1][i].pieceType = CellOccupator::pawn;
		g_ChessBoard[6][i].pieceType = CellOccupator::pawn;
	}
	
	
	g_ChessBoard[0][0].pieceType = CellOccupator::rook;
	g_ChessBoard[0][7].pieceType = CellOccupator::rook;
	g_ChessBoard[7][0].pieceType = CellOccupator::rook;
	g_ChessBoard[7][7].pieceType = CellOccupator::rook;

	g_ChessBoard[0][1].pieceType = CellOccupator::knight;
	g_ChessBoard[0][6].pieceType = CellOccupator::knight;
	g_ChessBoard[7][1].pieceType = CellOccupator::knight;
	g_ChessBoard[7][6].pieceType = CellOccupator::knight;

	g_ChessBoard[0][2].pieceType = CellOccupator::bishop;
	g_ChessBoard[0][5].pieceType = CellOccupator::bishop;
	g_ChessBoard[7][2].pieceType = CellOccupator::bishop;
	g_ChessBoard[7][5].pieceType = CellOccupator::bishop;

	g_ChessBoard[0][3].pieceType = CellOccupator::queen;
	g_ChessBoard[7][3].pieceType = CellOccupator::queen;
	
	g_ChessBoard[0][4].pieceType = CellOccupator::king;
	g_ChessBoard[7][4].pieceType = CellOccupator::king;
	
}
void DrawBoard()
{
	const float cellWidth{ g_WindowWidth / g_Cols };
	const float cellHeight{ g_WindowHeight / g_Rows };
	for (int row{ 1 }; row <= 8; ++row)
	{
		for (int col{ 1 }; col <= 8; ++col)
		{
			if ((row + col) % 2 == 0)
			{
				SetColor(g_StandardDarkColor);
			}
			else
			{
				SetColor(g_StandardWhiteColor);
			}
			const Rectf currentCellRect{ (col - 1) * cellWidth, (g_Rows - row) * cellHeight, cellWidth, cellHeight };
			FillRect(currentCellRect);
		}
	}
}
void DrawPieces()
{
	const float cellWidth{ g_WindowWidth / g_Cols };
	const float cellHeight{ g_WindowHeight / g_Rows };

	const float spriteWidth{ 700.f / 6 };
	const float spriteHeight{ 233.f / 2 };
	const float spriteXOffset{ 20.f };

	for (int row{ 1 }; row <= 8; ++row)
	{
		for (int col{ 1 }; col <= 8; ++col)
		{
			const int pieceSpriteIndex{ static_cast<int>(g_ChessBoard[row - 1][col - 1].pieceType) };
			const Point2f topLeft{ (col - 1) * cellWidth, (g_Rows - row) * cellHeight };
			Rectf srcRect{ 8.f + spriteWidth * (pieceSpriteIndex - 1), 12.f, spriteWidth - spriteXOffset, spriteHeight };

			if (g_ChessBoard[row - 1][col - 1].pieceType == CellOccupator::empty) {break;}

			if (!g_ChessBoard[row - 1][col - 1].isWhite)
			{
				srcRect.top += spriteHeight;
			}
			DrawTexture(g_ChessPiece, topLeft, srcRect);
			
		}
	}
}
void DeleteTextures()
{
	DeleteTexture(g_ChessPiece);
}

void TestCellCoordinate(const SDL_MouseButtonEvent& e)
{
	const float cellWidth{ g_WindowWidth / g_Cols };
	const float cellHeight{ g_WindowHeight / g_Rows };
	const int col{ static_cast<int>(e.x) / static_cast<int>(cellWidth) };
	const int row{ static_cast<int>(e.y) / static_cast<int>(cellHeight) };
	std::cout << g_Rows - row - 1 << "," << col << "\n";

	const Cell clickedCell{ g_ChessBoard[g_Rows - row - 1][col] };
	std::cout << "Coords: " << clickedCell.row << " , " << clickedCell.col << "\n";
	std::cout << "CellValue:" << static_cast<int>(clickedCell.pieceType) << "\n";
	std::cout << "IsWhite:" << clickedCell.isWhite << "\n";
}
#pragma endregion