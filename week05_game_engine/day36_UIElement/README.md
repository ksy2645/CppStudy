# Day 36 - UI Element Tree

## 목표
자체 엔진식 UI 시스템의 기본이 되는 UIElement Tree를 구현한다.

## 핵심 개념
- UI는 부모-자식 관계를 가진 트리 구조다.
- UIElement는 모든 UI 요소의 기본 클래스다.
- Panel, Text, Button은 UIElement를 상속한다.
- Parent는 참조만 하고, Children은 unique_ptr로 소유한다.

## 자체 엔진 / UI 툴 연결
이 구조는 HTML 유사 UI 파일, 드래그 앤 드롭 편집기, 속성 패널, 미리보기 시스템의 기반이 된다.