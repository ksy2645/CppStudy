# Day 38 - UI Reload

## 목표
런타임 도중 변경된 UI 파일을 핫로드 할 수 있도록 한다.

## 핵심 개념
- 트랜잭션 구조를 통해 실패 시 변경 되지 않도록한다.
- UIView의 초기 값을 기준으로 리로드를 한다.
- 데이터 바인딩 값은 건들지 않고, UI관련 캐싱 데이터만 갱신한다.

## 구현 내용
- UILoader::PrepareFromFile() 
- InventoryUIView::Reload()