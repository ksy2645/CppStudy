# Day 18 - State Machine Basics

## 목표
enum class와 간단한 상태 전이 로직으로 상태 머신의 기초를 이해한다.

## 구현 내용
- Monster state enum
- UpdateState
- Act
- 상태 출력
- 거리 기반 상태 전이
- Attack 쿨타임 구현
- Tick 구현

## 핵심 포인트
- 상태는 하나로 관리하는 것이 좋다.
- 상태 변경과 행동 실행은 분리하는 것이 좋다.
- Dead 같은 상태는 보통 우선순위가 높다.