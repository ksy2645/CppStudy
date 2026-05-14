# Day 32 - Error Handling and Defensive Code

## 목표
기존 인벤토리와 저장/로드 코드에 방어 코드를 추가한다.

## 핵심 개념
- Early Return
- Invalid State 차단
- 실패 시 상태 보존
- 외부 파일 검증
- assert와 runtime error handling의 차이

## 구현 내용
- AddItem / RemoveItem 입력 검증
- LoadFromSaveData bool 반환
- SaveSystem 로드 검증 강화
- 실패 테스트 케이스 작성

## 배운 점
돌아가는 코드보다 중요한 것은 잘못된 입력에도 안전하게 실패하는 코드다.