# Day 17 - Delta Time

## 목표
프레임 기반 이동과 시간 기반 이동의 차이를 이해하고, Delta Time의 필요성을 체감한다.

## 구현 내용
- MoveWithoutDeltaTime
- MoveWithDeltaTime
- 24fps / 30fps / 60fps / 75fps / 120fps 비교

## 핵심 포인트
- 속도는 초당 기준으로 생각한다.
- 프레임마다 speed * deltaTime만큼 이동한다.
- Delta Time이 없으면 FPS에 따라 게임 속도가 달라질 수 있다.