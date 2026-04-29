# Day 23 - Input and Movement

## 목표
입력 상태를 이동 방향으로 변환하고, Delta Time 기반으로 플레이어 위치를 갱신한다.

## 구현 내용
- InputState
- PlayerMover
- WASD 방향 변환
- 대각선 방향 정규화

## 핵심 포인트
- 입력은 방향을 만든다.
- 이동은 속도와 시간으로 계산한다.
- 대각선 이동은 정규화해야 한다.