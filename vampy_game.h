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
