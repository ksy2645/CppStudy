# Day 26 - Battle Simulation Expansion

## 목표
여러 캐릭터의 이동, 타겟 탐색, 공격 판정, 데미지 적용, 사망 처리를 단계별 전투 시뮬레이션으로 정리한다.

## 구현 내용
- Character
- BattleSimulation
- Team
- Cooldown
- Closest enemy search
- DamageEvent
- Remove dead characters

## 핵심 포인트
- 이동과 공격 판정은 분리한다.
- 데미지는 이벤트로 모았다가 적용한다.
- 죽은 캐릭터 제거는 데미지 적용 이후에 한다.
- Simulation이 전체 업데이트 순서를 조율한다.

## 추후 개선 아이디어

현재 공격 판정은 모든 캐릭터 이동이 끝난 뒤의 최종 위치를 기준으로 한다.

이 방식은 구조가 단순하고 업데이트 단계가 명확하지만, 빠르게 이동하는 타겟을 추적하는 근접 캐릭터가 공격 범위에 닿았던 순간을 놓칠 수 있다.

추후 개선 방향:
- AttackIntent를 사용해 이동 중 공격 기회가 발생했는지 기록한다.
- MoveIntent / PredictedPosition을 사용해 오브잭트의 예상 이동 지점을 저장한다.
- 예측 추적 가중치를 두어 target.from과 target.to 사이의 지점을 추적하게 한다.
- 가중치는 거리에 따라 조절 하고, offset값을 통해 예측 수준을 조정한다.
- 그리고 이동 속도에 비례하여 공격 범위보다 약간 더 움직이게 할 수도 있다.