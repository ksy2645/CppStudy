# Day 37 - UI Event and Data Binding

## 목표
UIElement Tree 위에서 Button 클릭 이벤트와 간단한 데이터 바인딩 구조를 구현한다.

## 핵심 개념
- ButtonElement는 ClickCallback을 가진다.
- UI 이벤트는 데이터 변경을 발생시킬 수 있다.
- TextElement는 데이터 상태를 표시한다.
- UIElement 포인터를 오래 들고 있기보다 UIElementID로 다시 조회하는 방식이 안전하다.
- Dirty Flag를 사용하면 데이터 변경과 UI 갱신 시점을 분리할 수 있다.

## 구현 내용
- Button Click callback
- PotionCountText 갱신
- InventoryUIView
- InventoryUI::Refresh
- Dirty Flag 구조