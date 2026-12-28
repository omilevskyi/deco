PROG=	deco

HDRS=	deco.h
HDRS+=	dir.h
HDRS+=	env.h
HDRS+=	menu.h
HDRS+=	rec.h
HDRS+=	scr.h

SRCS=	cap.c
SRCS+=	choice.c
SRCS+=	cmd.c
SRCS+=	com.c
SRCS+=	dir.c
SRCS+=	draw.c
SRCS+=	edit.c
SRCS+=	env.c
SRCS+=	ex.c
SRCS+=	help.c
SRCS+=	hexview.c
SRCS+=	key.c
SRCS+=	main.c
SRCS+=	menu.c
SRCS+=	mh.c
SRCS+=	pw.c
SRCS+=	rec.c
SRCS+=	run.c
SRCS+=	scr.c
SRCS+=	tty.c
SRCS+=	ut.c
SRCS+=	view.c

MAN=		${PROG}.1
MAN+=		${PROG}-ru.1
COMPRESS_CMD=	gzip --to-stdout --no-name --best

LOCALBASE?=	/usr/local

LLVM_DEFAULT?=	23
#CC=		${LOCALBASE}/bin/clang${LLVM_DEFAULT}
CLANG_FORMAT?=	${LOCALBASE}/llvm${LLVM_DEFAULT}/bin/clang-format
SCAN_BUILD?=	${LOCALBASE}/llvm${LLVM_DEFAULT}/bin/scan-build

CLANG_TIDY?=		${LOCALBASE}/llvm${LLVM_DEFAULT}/bin/clang-tidy
CLANG_TIDY_CHECKS?=	clang-analyzer-*,-clang-analyzer-security.insecureAPI.*
CLANG_TIDY_CHECKS+=	,bugprone-unhandled-code-paths
CLANG_TIDY_CHECKS+=	,performance-*
CLANG_TIDY_CHECKS+=	,portability-*
#CLANG_TIDY_CHECKS+=	,misc-*

CPPCHECK?=	${LOCALBASE}/bin/cppcheck


CFLAGS:=	-Oz ${CFLAGS:N-O*}
#LDFLAGS=	-Wl,-Oz

CFLAGS+=	-fomit-frame-pointer -fno-unwind-tables -fno-asynchronous-unwind-tables

CFLAGS+=	-flto=full -funified-lto -fsanitize=cfi-icall
LDFLAGS+=	-Wl,--lto=full
LDFLAGS+=	-Wl,--lto-O3

CFLAGS+=	-faddrsig
LDFLAGS+=	-Wl,--icf=all

CFLAGS+=	-ffunction-sections
CFLAGS+=	-fdata-sections
LDFLAGS+=	-Wl,--gc-sections

CFLAGS+=	-fstack-protector-strong
CFLAGS+=	-ftrivial-auto-var-init=zero
CFLAGS+=	-fzero-call-used-regs=all
CFLAGS+=	-Wformat -Wformat-security -Werror=format-security

LDFLAGS+=	-Wl,--build-id=none
LDFLAGS+=	-Wl,--as-needed
LDFLAGS+=	-Wl,--sort-common

MK_RELRO=	no
MK_PIE=		no
#NO_SHARED=	yes

CFLAGS+=	-DHAVE_EXECVPE=1
CFLAGS+=	-DULLDINITFILE='"/usr/local/share/deco/initfile"'
CFLAGS+=	-DULLDUMFILE='"/usr/local/share/deco/menu"'
CFLAGS+=	-DULLDEXFILE='"/usr/local/share/deco/profile"'
CFLAGS+=	-DLCLHELPDIR='"/usr/local/share/deco/help/"'

#CFLAGS+=	-I${LOCALBASE}/include

#LDFLAGS+=	-L${LOCALBASE}/lib
LDFLAGS+=	-lncurses

TEST_DIR?=	tests
TEST_HELPER=	${TEST_DIR}/test_support.c
TEST_SRCS!=	find ${TEST_DIR} -name 'test_*.c' -type f -not -name '${TEST_HELPER:T}'
TEST_MOD_SRCS=	env.c dir.c rec.c ut.c

TEST_CFLAGS=	${CFLAGS:N-Wmissing-variable-declarations} -I. -I${LOCALBASE}/include
TEST_LDFLAGS=	-L${LOCALBASE}/lib -lcriterion

.if empty(DEBUG)
MK_DEBUG_FILES=	no
.else
CFLAGS+=	-g
.endif

WARNS?=		6

CLEANFILES+=	.depend .depend.*.o ${PROG}.proj.cppcheck ${PROG}.debug ${PROG}.full
CLEANFILES+=	${TEST_SRCS:R} ${TEST_SRCS:R:S/$/.o/} ${TEST_DIR}/test_${PROG}
CLEANFILES+=	cmake_install.cmake
CLEANDIRS+=	.ccls-cache ${PROG}-cppcheck-build-dir build

.MAIN: all

install: .PHONY
	${INSTALL} -s ${PROG} ${DESTDIR}${PREFIX}/bin

test: .PHONY ${TEST_DIR}/test_${PROG}
	./${.ALLSRC}

${TEST_DIR}/test_${PROG}: ${HDRS} ${TEST_SRCS} ${TEST_HELPER} ${TEST_MOD_SRCS}
	${CC} ${TEST_CFLAGS} ${TEST_LDFLAGS} -o ${.TARGET} ${TEST_SRCS} ${TEST_HELPER} ${TEST_MOD_SRCS}

fmt: .PHONY
	${CLANG_FORMAT} --style=file --verbose -i ${HDRS} ${SRCS} ${TEST_SRCS}

scan-build: .PHONY
	( ${SCAN_BUILD} --use-cc=clang23 --status-bugs \
		-analyze-headers \
		-enable-checker core \
		-enable-checker deadcode \
		-enable-checker nullability \
		-enable-checker optin \
		-disable-checker optin.core.UnconditionalVAArg \
		-enable-checker security \
		-disable-checker security.insecureAPI.DeprecatedOrUnsafeBufferHandling \
		-enable-checker unix \
		${MAKE} clean all )

cppcheck: .PHONY
#.for _f in ${SRCS} ${HDRS}
	${CPPCHECK} --enable=all --inconclusive --check-level=exhaustive --force --error-exitcode=1 \
		--language=c --std=c99 --platform=unix64 \
		--suppress=missingIncludeSystem \
		--suppress=checkersReport ${SRCS} ${HDRS}
#.endfor

bear: .PHONY compile_commands.json

compile_commands.json: ${HDRS} ${SRCS}
	( bear --output ${.TARGET} -- ${MAKE} clean all )

clang-tidy: .PHONY compile_commands.json
#	${CLANG_TIDY} -p build -checks='clang-analyzer-*,bugprone-*,cert-*,misc-*' main.c
#	${CLANG_TIDY} -p build \
#		-checks='*' \
#		-checks='clang-analyzer-*,bugprone-*,cert-*,misc-*,performance-*,portability-*' \
#		--header-filter='.*' \
#		--system-headers \
#		--warnings-as-errors='*' \
#		${SRCS}
.for _f in ${SRCS}
	${CLANG_TIDY} \
		-p ${.CURDIR} \
		-checks='${CLANG_TIDY_CHECKS}' \
		--header-filter='^${.CURDIR}/.*' \
		--warnings-as-errors='*' \
		${_f}
.endfor

.sinclude "BSDmakefile.local"
.include <bsd.prog.mk>
