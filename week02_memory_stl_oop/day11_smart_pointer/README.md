# Day 11 - Smart Pointer

## 목표
smart pointer를 사용해 소유권을 코드에 표현하는 법을 익힌다.

## 구현 내용
- unique_ptr 예제
- shared_ptr 예제
- weak_ptr 예제
- use_count 확인
- lock 확인

## 핵심 포인트
- unique_ptr는 단일 소유권
- shared_ptr는 공유 소유권
- weak_ptr는 비소유 참조
- **shared_ptr사용 시 순환 참조가 발생 할 수 있는 위험이 있다.**