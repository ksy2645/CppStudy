# Day 42 - Hireachy Inspector Preview

## 목표
- Inspector를 표시하고 수정 할 수 있도록 구현

## 핵심 개념
- UIDocument와 UISystem 분리 관리
- EditorSession을 통해 UIDocument의 Inspector 수정

## 구현 내용
UIDocumentLoader
- File -> UIDocument 로 읽기

UIRuntimeBuilder
- UIDocument -> UISystem 으로 실제 UI 생성

UIRuntimeLoader
- Document와 Runtime 객체를 동시 제어

EditorSession
- UIDocument의 inspector를 읽기/수정
- Preview 제어
