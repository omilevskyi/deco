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

LLVM_DEFAULT?=	21
CLANG_FORMAT?=	clang-format${LLVM_DEFAULT}
SCAN_BUILD?=	scan-build${LLVM_DEFAULT}
CPPCHECK?=	cppcheck

LOCALBASE?=	/usr/local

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
TEST_MOD_SRCS=	env.c ut.c rec.c dir.c

TEST_CFLAGS=	${CFLAGS:N-Wmissing-variable-declarations} -I. -I${LOCALBASE}/include
TEST_LDFLAGS=	-L${LOCALBASE}/lib -lcriterion

.if empty(DEBUG)
MK_DEBUG_FILES=	no
.else
CFLAGS+=	-g
.endif

NO_WCAST_ALIGN=	yes
WARNS?=		2

CLEANFILES+=	.depend .depend.*.o ${PROG}.proj.cppcheck ${PROG}.debug ${PROG}.full
CLEANFILES+=	${TEST_SRCS:R} ${TEST_SRCS:R:S/$/.o/} ${TEST_DIR}/test_${PROG}
CLEANDIRS+=	.ccls-cache ${PROG}-cppcheck-build-dir build

.MAIN: all

install: .PHONY
	${INSTALL} -s ${PROG} ${DESTDIR}${PREFIX}/bin

test: .PHONY ${TEST_DIR}/test_${PROG}

${TEST_DIR}/test_${PROG}: .PHONY
	${CC} ${TEST_CFLAGS} -o ${.TARGET} ${TEST_SRCS} ${TEST_HELPER} ${TEST_MOD_SRCS} ${TEST_LDFLAGS}
	./${.TARGET}

fmt: .PHONY
	${CLANG_FORMAT} --verbose -i ${SRCS} ${TEST_SRCS}

analyze: .PHONY
	${SCAN_BUILD} --use-cc=clang --status-bugs make

cppcheck: .PHONY
	${CPPCHECK} --enable=all --inconclusive --check-level=exhaustive --force --error-exitcode=1 \
		--language=c --std=c99 --platform=unix64 \
		--suppress=missingIncludeSystem \
		--suppress=checkersReport ${SRCS:M*.c}

.sinclude "BSDmakefile.local"
.include <bsd.prog.mk>
