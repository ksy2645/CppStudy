# Day 19 - Timer and Cooldown

## 목표
Day 18에서도 구현했던 내용이지만 cooldown 형식으로 변경하여 구현해본다.
쿨타임과 타이머를 Delta Time 기반으로 구현하고, 상태 머신과 연결한다.

## 구현 내용
- Monster state
- Attack cooldown
- Cooldown remaining
- UpdateCooldown
- CanAttack
- Simulation loop

## 핵심 포인트
- 쿨타임은 시간 조건이다.
- 상태와 조건은 구분하는 것이 좋다.
- Delta Time으로 시간 기반 로직을 만든다.