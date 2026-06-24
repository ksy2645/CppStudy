# Day 41 - UIView Base and Lifecycle

## 목표
- UIView 에서 공통적으로 사용할 부분 분리

## 핵심 개념
- UIView에서 사용할 공통 함수 부분을 부모 클래스로 만든다.

## 구현 내용
UIView
- 공통 Load / Reload / Unload / Update 관리
- FilePath / ParentID / RootID 관리
- Lifecycle 상태 관리
- Dirty Flag 관리

InventoryUIView
- Inventory 전용 UIElementID 관리
- UI 기본 상태 설정
- Button Event Binding