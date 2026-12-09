#pragma once
class VampyGame {
 public:

  void loop();





  VampyGame() = default;
  virtual ~VampyGame() = default;

 private:
  int id = 0;

  VampyGame(const VampyGame&) = delete;
  VampyGame& operator=(const VampyGame&) = delete;
  VampyGame(VampyGame&&) = delete;
  VampyGame& operator=(VampyGame&&) = delete;
};

#define SPRITE_LIST(X) \
X(PLACEHOLDER_result)

#define MAKE_ENUM(name) k_##name,


extern const wchar_t* const kSpriteNames[];


enum { 
	SPRITE_LIST(MAKE_ENUM)
	kCount 
};

struct SpriteData {
  Microsoft::WRL::ComPtr<ID2D1Bitmap1> bitmap;

  int frame_width = 0;
  int frame_height = 0;
  int columns = 1;
  int frame_count = 1;
  float fps = 1.0f;
  bool loop = true;
};

extern std::array<SpriteData, kCount> g_sprites;
