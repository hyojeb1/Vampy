#pragma once
#include "pre_compiled_header.h"
#include "Timer.h"


LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);

class VampyGame {
 public:
  VampyGame() = default;
  virtual ~VampyGame() = default;

  bool CreateWnd(const wchar_t* className, const wchar_t* windowName, int width,
              int height);
  void InitGame();


  void RunGame();
      


  void DeleteWnd();
  
  




  void* Gethandle() const { return hwnd_; }
  const int& GetWidth() const { return width_; }
  const int& GetHeight() const { return height_; }

  


 private:
  friend LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam,
                                    LPARAM lparam);

  HWND hwnd_ = HWND();
  int width_ = 1920;
  int height_ = 1080;

  const wchar_t* class_name = L"VampyClass";
  const wchar_t* window_name = L"Vampy";


  std::unique_ptr<GameTimer> timer_ = nullptr;













  // 이동 복사 대입 복사 대입 금!
  VampyGame(const VampyGame&) = delete;
  VampyGame& operator=(const VampyGame&) = delete;
  VampyGame(VampyGame&&) = delete;
  VampyGame& operator=(VampyGame&&) = delete;
};
