#pragma once

// Windows 헤더의 min/max 매크로가 표준 함수와 충돌하지 않게 합니다.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#if defined(_WIN32) && defined(_MSC_VER)
// 오류 화면에 표시된 비표준 철자(De2ef)를 정상 SAL 이름으로 연결합니다.
// 이 별칭을 sal.h보다 먼저 정의하여 뒤이어 읽는 헤더에도 적용합니다.
#ifndef _De2ef_prepost_opt_z_
#define _De2ef_prepost_opt_z_ _Deref_prepost_opt_z_
#endif

// CRT 헤더보다 SAL 정의를 먼저 읽습니다.
#include <sal.h>

// 일부 SDK/CRT 헤더 조합에서 이 주석 매크로가 누락되는 경우만 보완합니다.
// SAL은 정적 분석용 주석이며 게임의 실행 로직은 바꾸지 않습니다.
#ifndef _Deref_prepost_opt_z_
#if defined(_Deref_pre_opt_z_) && defined(_Deref_post_opt_z_)
#define _Deref_prepost_opt_z_ _Deref_pre_opt_z_ _Deref_post_opt_z_
#else
#define _Deref_prepost_opt_z_
#endif
#endif
#endif
