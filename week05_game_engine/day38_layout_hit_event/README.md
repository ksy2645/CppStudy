# Day 38 - UI Layout, Hit Test, Event Routing

## 목표
UIElement에 위치와 크기 정보를 추가하고, 마우스 클릭 좌표를 기반으로 가장 위에 있는 UIElement를 찾은 뒤 이벤트를 전달한다.

## 핵심 개념
- UIElement는 local position과 size를 가진다.
- world position은 parent chain을 따라 누적 계산한다.
- Hit Test는 screen position이 UIElement 영역 안에 있는지 검사한다.
- 렌더링 순서와 이벤트 우선순위를 맞추기 위해 children은 역순으로 검사한다. (추후 우선순위에 대해 정리 필요.)
- inactive UIElement는 이벤트 대상에서 제외한다.

## 구현 내용
- UIElement::GetWorldPosition()
- UIElement::ContainsPoint()
- UISystem::FindTopMostElementAt()
- UISystem::RouteMouseClick()
- InventoryUIView 좌표 기반 클릭 테스트