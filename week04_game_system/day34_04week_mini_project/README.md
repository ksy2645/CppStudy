# Day 34 - Week 4 Mini Project

## 목표
인벤토리, 아이템 사용, 이벤트 로그, 저장/로드를 연결한 미니 텍스트 RPG 시스템을 만든다.

## 구현 기능
- Character
- HealthComponent
- InventoryComponent
- UseItem
- Health Potion 회복
- Character, HealthComponent, InventoryComponent 콜백 구현
- Logger 이벤트 기록
- SaveSystem
- PlayerSaveData 저장/로드

## 핵심 설계
- Component 위주의 설계.
- Class간 비종속정인 설계.
- SaveData는 저장 전용 데이터다.
- BattleLog는 이벤트를 통해 시스템 변화 기록을 담당한다.
- ErrorCode와 ErrorMessage를 하나의 구조로 묶기.

## 현재 정책
- mLastErr 대신 ErrCode + ErrMessage 구조체로 Result 반환 (멤버 변수의 const를 유지 할 수 있도록)
- HP가 가득 차 있으면 포션 사용 실패
- Weapon 타입 아이템은 UseItem 실패
- 아이템 사용에 문제가 생겼을 때. 유저의 무한 어뷰징을 막아 추후 복구가 쉽도록 정책을 정할 필요가 있다.
└─ Item 사용 시 CanApplyEffect -> Remove -> ApplyEffect를 하도록 순서를 정한다.
- SaveData를 로드할 때 트렌젝션구조를 사용하여 실패시 적용되지 않도록 한다.
- 저장 파일에는 ItemID와 Count만 저장하고 ItemData는 저장하지 않는다. ItemData는 추후 Database나 DataSheet에서 관리한다.

## 새로운 정보
- 생성자에서 변수 초기화 순서는 멤버변수 선언 순서가 강제됨으로 초기화 순서와 멤버변수 선언 순서를 일치 시켜서 혼란을 방지해야된다.