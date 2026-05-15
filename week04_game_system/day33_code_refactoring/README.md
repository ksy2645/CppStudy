# Day 33 - Code Quality and Refactoring

## 목표
기존 저장/로드 및 인벤토리 코드를 기능 추가 없이 더 읽기 쉽고 안전하게 리팩토링한다.

## 리팩토링 기준
- 함수는 하나의 책임을 가진다.
- public 함수는 전체 흐름을 보여준다.
- 세부 파싱/검증은 private helper로 분리한다.
- magic string은 상수화한다.
- 실패 처리는 일관된 방식으로 처리한다.
- 리팩토링 후 기존 동작은 유지되어야 한다.

## 오늘 정리한 것
- SaveSystem LastError 정책 -> clear 및 Fail함수 추가
- Save 태그 상수화
- magic string 정리
- Save 경로 cpp로 이동
- SaveSystem 함수 이름 정리
- enum class 의 ToString 작성
- inventoryComponent::LoadFromSaveData 함수에서 트랜잭션 처리 개선 

## 고민 해본 것
- SaveSystem의 static화
```
객체형 SaveSystem:
- LastError를 가질 수 있음
- 경로 상태를 가질 수 있음

static SaveSystem:
- 사용이 간단함
- 상태 관리가 어려움
```

- 함수 네이밍 방식
```
자연스러운 네이밍 WriteTaggedInventorySlot, WriteRawInventorySlot
- 자연스러움
- 함수 읽기 불편하고, 기능별 검색하는데 문제가 있음

기능적 네이밍 WriteInventorySlotTagged, WriteInventorySlotARw
- 관련 함수끼리 읽기/검색 편함
```

- 검증 이원화를 어떻게 하면 피할 수 있는지 고민
```
- 기능 함수 안에 검증 부분을 함수로 따로 만들어 처리
- 핵심 기능을 함수로 만들고, 호출 함수를 랩핑하여 사용
```

