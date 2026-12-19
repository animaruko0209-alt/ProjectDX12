#include <Windows.h>
#include "FrameWork/Window/Window.h"
#include "FrameWork/DirectX/DirectX.h"

//	メモリリークチェック用
#if _DEBUG
#define _CRTDBG_MAP_ALLOC 
#include <stdlib.h>
#include <crtdbg.h>
#endif

int APIENTRY WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
#if _DEBUG
	//	メモリ解放漏れチェック用
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
	//	ウィンドウ初期化
	Window::Create();
	Window* WindowInstance = Window::GetInstance();
	WindowInstance->Initialize("DirectX12", 0, 0);
	//	DirectX初期化
	DirectX::Create();
	DirectX* DirectXInstance = DirectX::GetInstance();
	DirectXInstance->Initialize(
		WindowInstance->GetWindowHandle(),
		static_cast<UINT>(Window::Width),
		static_cast<UINT>(Window::Height));

	while (WindowInstance->IsQuitMessage() == false)
	{
		if (WindowInstance->IsUpdateMessage() == false)
		{
			/*
			* メイン処理
			* ゲームの更新を実行する
			*/
			DirectXInstance->BegineRendering(0.5f, 0.5f, 0.5f, 1.0f);
			/*
			* 描画処理
			* 画面をクリアしてフリップまで描画処理を行う
			*/
			DirectXInstance->Flip();
		}
	}
	//	インスタンスの解放
	DirectXInstance->Release();
	WindowInstance->Release();
	return 0;
}