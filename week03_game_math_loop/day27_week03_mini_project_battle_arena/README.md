# Week 03 Mini Project - Battle Arena Simulation

## 목표
3주차에서 배운 Vector2, Delta Time, 상태, 쿨타임, 충돌/거리 판정, 여러 오브젝트 업데이트 구조를 사용해 간단한 전투 시뮬레이션을 만든다.
이번에는 26일차와 다른점은 거의 없는 정리용입니다.

## 핵심 구조
- Character는 개별 캐릭터의 데이터와 행동을 담당한다.
- BattleSimulation은 전체 전투 흐름을 조율한다.
- DamageEvent를 사용해 공격 판정과 데미지 적용을 분리한다.
- BattleLog를 사용해 전투 전체 로그를 기록한다.

## Update Phase
1. Cooldown Phase
2. Target Selection Phase
3. Movement Phase
4. Attack Event Collection Phase
5. Damage Application Phase
6. Dead Removal Phase

## 현재 전투 규칙
- 모든 캐릭터 이동이 끝난 뒤 최종 위치 기준으로 공격 판정을 한다.
- 공격 범위 안에 있고 쿨타임이 끝났으면 공격 이벤트를 생성한다.
- DamageEvent는 해당 프레임 안에서만 사용한다.
- 죽은 캐릭터는 데미지 적용 이후 제거한다.

## 추후 개선 아이디어
현재 공격 판정은 모든 캐릭터 이동이 끝난 뒤의 최종 위치를 기준으로 한다.

이 방식은 구조가 단순하고 업데이트 단계가 명확하지만, 빠르게 이동하는 타겟을 추적하는 근접 캐릭터가 공격 범위에 닿았던 순간을 놓칠 수 있다.

추후 개선 방향:
- AttackIntent를 사용해 이동 중 공격 기회가 발생했는지 기록한다.
- MoveIntent / PredictedPosition을 사용해 오브잭트의 예상 이동 지점을 저장한다.
- 예측 추적 가중치를 두어 target.from과 target.to 사이의 지점을 추적하게 한다.
- 가중치는 거리에 따라 조절 하고, offset값을 통해 예측 수준을 조정한다.
- 그리고 이동 속도에 비례하여 공격 범위보다 약간 더 움직이게 할 수도 있다.