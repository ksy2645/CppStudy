# Day 28 - Item System Design

## 목표
아이템 정의 데이터와 실제 보유 데이터를 분리한 인벤토리 시스템을 구현한다.

## 핵심 구조
- ItemData: 아이템 고정 데이터
- InventorySlot: 실제 보유 상태
- InventoryComponent: 슬롯과 아이템 데이터를 관리

## 구현 기능
- 아이템 데이터 등록
- 아이템 추가
- 아이템 제거
- 아이템 출력
- 없는 아이템 ID 방어
- MaxStack 초과 방어

## Unreal 연결
- ItemData는 DataAsset/DataTable과 연결된다.
- InventoryComponent는 ActorComponent 구조와 연결된다.