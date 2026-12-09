#pragma once

#include "Timer.h"
#include "vampy_game.h"

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

class GameCore {
 public:
  GameCore() = default;
  virtual ~GameCore() = default;

  bool CreateWnd(const wchar_t* className, const wchar_t* windowName, int width,
              int height);
  void InitGame();
  void RunGame();
  void EndGame();    
  void DeleteWnd();
 
  void* Gethandle() const { return hwnd_; }
  const int& GetWidth() const { return width_; }
  const int& GetHeight() const { return height_; }

  void LoadAssets();
  void CleanAssets();

 private:
  friend LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam,
                                    LPARAM lparam);

  HWND hwnd_ = HWND();
  int width_ = 1920;
  int height_ = 1080;

  const wchar_t* class_name = L"VampyClass";
  const wchar_t* window_name = L"Vampy";


  std::unique_ptr<GameTimer> timer_ = nullptr;
  std::unique_ptr<VampyGame> game_ = nullptr;



  // 이동 복사 대입 복사 대입 금지!
  GameCore(const GameCore&) = delete;
  GameCore& operator=(const GameCore&) = delete;
  GameCore(GameCore&&) = delete;
  GameCore& operator=(GameCore&&) = delete;
};


