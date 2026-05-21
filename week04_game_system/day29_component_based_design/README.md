# Day 29 - Component Based Design

## 목표
캐릭터의 기능을 HealthComponent, InventoryComponent, MovementComponent 같은 독립 컴포넌트로 분리한다.

## 핵심 개념
- 상속보다 조합을 우선 고려한다.
- Character는 모든 기능을 직접 처리하지 않는다.
- 각 Component는 자기 책임만 가진다.

## 구현 내용
- HealthComponent
- InventoryComponent
- MovementComponent
- Character가 컴포넌트를 소유
- 데미지/회복/아이템/이동 추가 테스트

## Unreal 연결
Unreal에서는 이런 기능 분리가 UActorComponent 구조로 이어진다.