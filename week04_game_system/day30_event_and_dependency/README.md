# Day 30 - Event and Dependency

## 목표
HealthComponent가 BattleLog같은 외부 객체를 직접 알지 않도록 이벤트 기반 구조를 만든다.

## 핵심 개념
- 직접 호출은 의존성을 만든다.
- 이벤트는 발생자와 처리자를 분리한다.
- HealthComponent는 체력 변경 사실만 알린다.
- InventoryComponent는 체력 변경 사실만 알린다.
- BattleLog는 외부에서 이벤트를 등록해 로그를 기록한다.

## 구현 내용
- OnHealthChanged (health)
- OnDamagedChanged (health)
- OnHealedChanged (health)
- OnDeath (health)
- OnAdded (inventory)
- OnRmoved (inventory)
- BattleLog
- vector<std::function>, std::function 기반 callback

## Unreal 연결
이 구조는 Unreal의 Delegate / Multicast Delegate 개념과 연결된다.