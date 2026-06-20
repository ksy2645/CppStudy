# Day 38 - UI Load and Parsing

## 목표
파일로 저장된 UIElement 계층 구조 파일을 불러와 파싱하여 UIElement를 구성합니다.

## 핵심 개념
- 특정 포멧으로 저장된 UI 구조를 불러옵니다.
- 불러온 UI 구조를 파싱하여 UIElementDesc 리스트를 구성합니다.
- 유효한 포멧인지 검증을 합니다.
- UIElementDesc 정보를 토대로 실제 UIElement들을 생성합니다.

## 구현 내용
- UILoader 구현
- UILoader::ParseFile()
- UILoader::ShouldSkipLine()
- UILoader::BuildElements()
- UILoader::ValidateAndResolveParents()
- UILoader::BuildElements()