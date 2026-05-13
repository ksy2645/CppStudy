# Day 31 - Save / Load Design

## 목표
런타임 객체와 저장 데이터를 분리하고, 인벤토리 상태를 텍스트 파일로 저장/로드한다.

## 핵심 개념
- InventoryComponent는 런타임 객체다.
- InventorySaveData는 저장 전용 데이터다.
- ItemData는 게임 정의 데이터이므로 저장하지 않는다.
- 저장 파일에는 ItemID와 Count, PlayerName만 저장한다.
- 로드 후 ItemID를 통해 ItemData를 다시 참조한다.
- 버전 관리를 위한 Version을 추가한다.

## 구현 기능
- MakeSaveData
- LoadFromSaveData
- SaveInventoryToFile
- LoadInventoryFromFile
- SavePlayerToFile
- LoadPlayerFromFile

## 주의점
- 로드 시 잘못된 값 검증 필요
- SaveSystem과 InventoryComponent의 책임을 분리하는 것이 좋다