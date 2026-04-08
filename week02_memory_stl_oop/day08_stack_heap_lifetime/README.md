# Day 08 - Stack, Heap, Lifetime

## 목표
stack과 heap의 차이, 객체 수명, dangling pointer, memory leak 개념을 이해한다.

## 구현 내용
- stack 변수 생성
- heap 변수 생성
- 배열의 heap 변수 생성
- 값 변경
- delete/delete[]와 nullptr 처리
- dangling pointer 예제
- memory leak 예제

## 핵심 포인트
- stack 변수는 스코프가 끝나면 사라진다.
- heap 메모리는 직접 해제해야 한다.
- 객체 수명을 무시하면 위험한 포인터가 생긴다.