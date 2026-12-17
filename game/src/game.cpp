#include "game.h"
#include <iostream>
using namespace utils;

#pragma region gameFunctions

// Load textures and initialize other resources here.
void Start()
{
	InitTextures();
	InitNewGame();
}

// Draw your game objects here.
void Draw()
{
	ClearBackground(g_MenuBackgroundColor); // Clear the background with a default color
	if (g_GameState == GameState::noGame)
	{
		DrawMenu();
	}
	else
	{
		DrawBoard();
		DrawSelectedCell();
		DrawPieces();
	}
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
	//TestCellCoordinate(e);

	if (g_GameState == GameState::noGame)
	{
		IsMenuButtonClicked(e);
	}
	else if (g_GameState == GameState::vsFriend)
	{
		IsCellClicked(e);
	}
	else
	{
		IsCellClicked(e);
	}
}

#pragma endregion inputHandling

#pragma region myFunctionDefinitions
void InitNewGame()
{
	InitBoard();
}
void InitTextures()
{
	if (!TextureFromFile("Sprites/pieceSprites.png", g_ChessPiece))
	{
		std::cout << "Error loading pieceSprites\n";
	}

	const std::string fontPath{ "Fonts/Trebuchet.ttf" };
	const std::string vsFriendText{ "Play VS Friend" };
	const std::string vsBotText{ "Play VS Bot" };
	if (!TextureFromString(vsFriendText, fontPath, g_TextSize, g_TextColor, g_VSFriendText))
	{
		std::cout << "Error loading vsFriendText\n";
	}
	if (!TextureFromString(vsBotText, fontPath, g_TextSize, g_TextColor, g_VSBotText))
	{
		std::cout << "Error loading vsBotText\n";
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

	g_IsWhiteTurn = true;
}
void DrawMenu()
{

	const float mainMenuWidth{ 550.f };
	const float mainMenuHeight{ 450.f };
	const float mainMenuOutlineWidth{ 30.f };
	const Rectf mainMenuRect{ g_WindowWidth / 2 - mainMenuWidth / 2, g_WindowHeight / 2 - mainMenuHeight / 2, mainMenuWidth, mainMenuHeight };
	const Rectf mainMenuOutline{ 
		mainMenuRect.left - mainMenuOutlineWidth, 
		mainMenuRect.top - mainMenuOutlineWidth, 
		mainMenuRect.width + mainMenuOutlineWidth * 2, 
		mainMenuRect.height + mainMenuOutlineWidth * 2 
	};
	SetColor(0.f, 0.f, 0.f);
	FillRect(mainMenuOutline);
	SetColor(g_MenuGreyColor);
	FillRect(mainMenuRect);

	DrawVSFriendButton();
	DrawVSBotButton();
}
void DrawVSFriendButton()
{
	SetColor(g_MenuButtonColor);
	FillRect(g_FriendButtonRect);

	const float friendImageSize{ 50.f };
	const Point2f textTopLeft{ g_FriendButtonRect.left + friendImageSize * 1.5f, g_FriendButtonRect.top + g_TextSize / 2};
	DrawTexture(g_VSFriendText, textTopLeft);
}
void DrawVSBotButton()
{
	SetColor(g_MenuButtonColor);
	FillRect(g_BotButtonRect);

	const float botImageSize{ 50.f };
	const Point2f textTopLeft{ g_BotButtonRect.left + botImageSize * 1.5f, g_BotButtonRect.top + g_TextSize / 2 };
	DrawTexture(g_VSBotText, textTopLeft);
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
	const float spriteHeight{ 232.f / 2 };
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
	DeleteTexture(g_VSFriendText);
	DeleteTexture(g_VSBotText);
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
void IsMenuButtonClicked(const SDL_MouseButtonEvent& e)
{
	if (e.x < g_FriendButtonRect.left + g_MenuButtonWidth && e.x > g_FriendButtonRect.left)
	{
		if (e.y < g_FriendButtonRect.top + g_FriendButtonRect.height && e.y > g_FriendButtonRect.top)
		{
			std::cout << "Friend Button clicked\n";
			InitNewGame();
			g_GameState = GameState::vsFriend;
		}
		if (e.y < g_BotButtonRect.top + g_BotButtonRect.height && e.y > g_BotButtonRect.top)
		{
			std::cout << "Bot Button clicked\n";
			InitNewGame();
			g_GameState = GameState::vsBot;
		}
	}
}
void IsCellClicked(const SDL_MouseButtonEvent& e)
{
	const float cellWidth{ g_WindowWidth / g_Cols };
	const float cellHeight{ g_WindowHeight / g_Rows };
	const int col{ static_cast<int>(e.x) / static_cast<int>(cellWidth) };
	const int row{ static_cast<int>(e.y) / static_cast<int>(cellHeight) };

	if (g_GameState == GameState::vsFriend)
	{
		if (g_ChessBoard[g_Rows - row - 1][col].isWhite && g_IsWhiteTurn)
		{
			g_SelectedCell = g_ChessBoard[g_Rows - row - 1][col];
		}
		else if ((g_ChessBoard[g_Rows - row - 1][col].pieceType != CellOccupator::empty) && (!g_IsWhiteTurn) && (!g_ChessBoard[g_Rows - row - 1][col].isWhite))
		{
			g_SelectedCell = g_ChessBoard[g_Rows - row - 1][col];
		}
	}
	else if (g_GameState == GameState::vsBot)
	{
		if (g_ChessBoard[g_Rows - row - 1][col].isWhite && g_IsWhiteTurn)
		{
			g_SelectedCell = g_ChessBoard[g_Rows - row - 1][col];
		}
	}
}
void DrawSelectedCell()
{
	const float cellWidth{ g_WindowWidth / g_Cols };
	const float cellHeight{ g_WindowHeight / g_Rows };
	const Rectf cellRect{ g_SelectedCell.col * cellWidth - cellWidth, (g_Rows - g_SelectedCell.row) * cellHeight, cellWidth, cellHeight };
	SetColor(g_HighlightedColor);
	FillRect(cellRect); 
}
void DrawMoveDot()
{
	return; // to-do
}
void DrawCaptureRing()
{
	return; // to-do
}
#pragma endregion