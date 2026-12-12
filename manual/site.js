/* ============================================================
   MidiEditor AI — Website Global JS (site.js)
   Navigation, scroll effects, carousel, counters, reveal, notes
   ============================================================ */
(function () {
    'use strict';

    // Language pages: scripts/manual_i18n.py writes the translated pages into
    // one folder per language (de/, fr/, ...) together with a copy of this
    // file in which I18N_ROOT (the way back to the English site), I18N_LANG
    // (the language folder) and the TEXT strings are set for that language.
    // The English site keeps these values.
    var I18N_ROOT = '';
    var I18N_LANG = '';
    var TEXT = {
        themePreviewAlt: '%1 Theme Preview',
        languageLabel: 'Language: %1'
    };

    // ----------------------------------------------------------
    // 1. Sticky nav — add .scrolled class
    // ----------------------------------------------------------
    var nav = document.querySelector('.site-nav');
    if (nav) {
        window.addEventListener('scroll', function () {
            nav.classList.toggle('scrolled', window.scrollY > 20);
        }, { passive: true });
    }

    // ----------------------------------------------------------
    // 2. Mobile hamburger toggle
    // ----------------------------------------------------------
    var burger = document.querySelector('.nav-hamburger');
    var navLinks = document.querySelector('.nav-links');
    if (burger && navLinks) {
        burger.addEventListener('click', function () {
            navLinks.classList.toggle('open');
            burger.setAttribute('aria-expanded',
                navLinks.classList.contains('open') ? 'true' : 'false');
        });
        // Close on clicking a link
        navLinks.querySelectorAll('a').forEach(function (a) {
            a.addEventListener('click', function () {
                navLinks.classList.remove('open');
                burger.setAttribute('aria-expanded', 'false');
            });
        });
    }

    // ----------------------------------------------------------
    // 3. Intersection Observer — reveal on scroll
    // ----------------------------------------------------------
    var reveals = document.querySelectorAll('.reveal, .feature-card');
    if (reveals.length && 'IntersectionObserver' in window) {
        var revealObs = new IntersectionObserver(function (entries) {
            entries.forEach(function (e) {
                if (e.isIntersecting) {
                    e.target.classList.add('visible');
                    revealObs.unobserve(e.target);
                }
            });
        }, { threshold: 0.12 });
        reveals.forEach(function (el) { revealObs.observe(el); });
    } else {
        // Fallback: show everything
        reveals.forEach(function (el) { el.classList.add('visible'); });
    }

    // ----------------------------------------------------------
    // 4. Animated stat counters
    // ----------------------------------------------------------
    function animateCounter(el) {
        var target = parseInt(el.getAttribute('data-target'), 10);
        var suffix = el.getAttribute('data-suffix') || '';
        var duration = 1600;
        var start = 0;
        var startTime = null;
        function step(ts) {
            if (!startTime) startTime = ts;
            var progress = Math.min((ts - startTime) / duration, 1);
            // ease out quad
            var eased = 1 - (1 - progress) * (1 - progress);
            var current = Math.floor(eased * target);
            el.textContent = current + suffix;
            if (progress < 1) requestAnimationFrame(step);
        }
        requestAnimationFrame(step);
    }
    // Shared parse of changelog.html — used by bugfix counter and What's New card
    var changelogDocReady = (typeof fetch === 'function' && !I18N_LANG)
        ? fetch('changelog.html')
            .then(function (r) { return r.ok ? r.text() : Promise.reject(); })
            .then(function (html) {
                return new DOMParser().parseFromString(html, 'text/html');
            })
            .catch(function () { return null; })
        : Promise.resolve(null);

    // The bugfix count is written into index.html by scripts/build_changelog.py
    // (the fix entries of every release); nothing to fetch for it here.
    var bugfixReady = null;

    // Dynamic "What's New" card from changelog (latest version)
    (function populateWhatsNew() {
        var card = document.querySelector('.whats-new');
        // A language page keeps its translated card; the changelog is English.
        if (!card || I18N_LANG) return;
        changelogDocReady.then(function (doc) {
            if (!doc) return; // keep hardcoded fallback
            var latest = doc.querySelector('.cl-version');
            if (!latest) return;
            var version = latest.getAttribute('data-version') || '';
            var dateText = (latest.querySelector('.cl-date') || {}).textContent || '';
            var titleText = (latest.querySelector('.cl-title') || {}).textContent || '';
            var summaryItems = latest.querySelectorAll('.cl-summary > li');
            if (!version || !summaryItems.length) return;

            // Format YYYY-MM-DD → "Month YYYY"
            var months = ['January','February','March','April','May','June',
                          'July','August','September','October','November','December'];
            var prettyDate = dateText;
            var dm = /^(\d{4})-(\d{2})/.exec(dateText);
            if (dm) prettyDate = months[parseInt(dm[2], 10) - 1] + ' ' + dm[1];

            var heading = 'v' + version + ' \u2014 ' + prettyDate;
            var ul = document.createElement('ul');
            summaryItems.forEach(function (li) {
                var clone = li.cloneNode(true);
                clone.removeAttribute('class');
                clone.removeAttribute('style');
                ul.appendChild(clone);
            });

            // Replace heading + bullet list, keep badge and "View Full Changelog" link
            var existingH3 = card.querySelector('h3');
            if (existingH3) existingH3.textContent = heading;
            var existingUl = card.querySelector('ul');
            if (existingUl) {
                existingUl.replaceWith(ul);
            } else if (existingH3) {
                existingH3.insertAdjacentElement('afterend', ul);
            }

            if (titleText) {
                var sub = card.querySelector('.whats-new-subtitle');
                if (!sub) {
                    sub = document.createElement('p');
                    sub.className = 'whats-new-subtitle';
                    if (existingH3) existingH3.insertAdjacentElement('afterend', sub);
                }
                sub.textContent = titleText;
            }
        });
    })();

    var statEls = document.querySelectorAll('.stat-number[data-target]');
    if (statEls.length && 'IntersectionObserver' in window) {
        var statObs = new IntersectionObserver(function (entries) {
            entries.forEach(function (e) {
                if (e.isIntersecting) {
                    // Wait for bugfix fetch before animating that counter
                    if (e.target.id === 'stat-bugfixes' && bugfixReady) {
                        bugfixReady.then(function () {
                            animateCounter(e.target);
                        });
                    } else {
                        animateCounter(e.target);
                    }
                    statObs.unobserve(e.target);
                }
            });
        }, { threshold: 0.5 });
        statEls.forEach(function (el) { statObs.observe(el); });
    }

    // ----------------------------------------------------------
    // 5. Showcase Carousel
    // ----------------------------------------------------------
    var track = document.querySelector('.showcase-track');
    var slides = document.querySelectorAll('.showcase-slide');
    var dots = document.querySelectorAll('.showcase-dots .dot');
    var prevBtn = document.querySelector('.showcase-btn.prev');
    var nextBtn = document.querySelector('.showcase-btn.next');
    var currentSlide = 0;

    function goToSlide(idx) {
        if (!track || !slides.length) return;
        currentSlide = ((idx % slides.length) + slides.length) % slides.length;
        track.style.transform = 'translateX(-' + (currentSlide * 100) + '%)';
        dots.forEach(function (d, i) { d.classList.toggle('active', i === currentSlide); });
    }
    if (prevBtn) prevBtn.addEventListener('click', function () { goToSlide(currentSlide - 1); });
    if (nextBtn) nextBtn.addEventListener('click', function () { goToSlide(currentSlide + 1); });
    dots.forEach(function (dot, i) {
        dot.addEventListener('click', function () { goToSlide(i); });
    });
    // Auto-advance every 6s
    if (slides.length > 1) {
        setInterval(function () { goToSlide(currentSlide + 1); }, 6000);
    }

    // ----------------------------------------------------------
    // 6. Floating music notes (hero background)
    // ----------------------------------------------------------
    var noteContainer = document.querySelector('.floating-notes');
    if (noteContainer && !window.matchMedia('(prefers-reduced-motion: reduce)').matches) {
        var symbols = ['\u266A', '\u266B', '\u266C', '\u2669', '\u{1D11E}', '\u{1D160}'];
        for (var i = 0; i < 15; i++) {
            var span = document.createElement('span');
            span.className = 'note';
            span.textContent = symbols[i % symbols.length];
            span.style.left = (Math.random() * 100) + '%';
            span.style.fontSize = (1 + Math.random() * 1.5) + 'rem';
            span.style.animationDuration = (8 + Math.random() * 12) + 's';
            span.style.animationDelay = (Math.random() * 10) + 's';
            span.style.opacity = '0';
            noteContainer.appendChild(span);
        }
    }

    // ----------------------------------------------------------
    // 7. Scroll-to-top button
    // ----------------------------------------------------------
    var scrollBtn = document.querySelector('.scroll-top');
    if (scrollBtn) {
        window.addEventListener('scroll', function () {
            scrollBtn.classList.toggle('visible', window.scrollY > 400);
        }, { passive: true });
        scrollBtn.addEventListener('click', function () {
            window.scrollTo({ top: 0, behavior: 'smooth' });
        });
    }

    // ----------------------------------------------------------
    // 8. Smooth anchor scrolling (for same-page #links)
    // ----------------------------------------------------------
    document.querySelectorAll('a[href^="#"]').forEach(function (a) {
        a.addEventListener('click', function (e) {
            var target = document.querySelector(a.getAttribute('href'));
            if (target) {
                e.preventDefault();
                target.scrollIntoView({ behavior: 'smooth' });
            }
        });
    });

    // ----------------------------------------------------------
    // 9. Theme Preview Switcher (with auto-carousel)
    // ----------------------------------------------------------
    var themeTabs = document.querySelectorAll('.theme-tab');
    var previewImg = document.querySelector('.theme-preview-img');
    if (themeTabs.length && previewImg) {
        var themeKeys = ['midieditor_ai', 'dark', 'light', 'classic', 'sakura', 'amoled', 'material_dark'];
        var themeMap = {
            midieditor_ai: 'screenshots/MidiEditor_AI_theme.png',
            dark: 'screenshots/dark_theme.png',
            light: 'screenshots/light_theme.png',
            classic: 'screenshots/classic_theme.png',
            sakura: 'screenshots/sakura_theme.png',
            amoled: 'screenshots/amoled_theme.png',
            material_dark: 'screenshots/material_dark_theme.png'
        };
        var currentThemeIdx = 0;
        var themeTimer = null;

        function switchTheme(idx) {
            idx = ((idx % themeKeys.length) + themeKeys.length) % themeKeys.length;
            currentThemeIdx = idx;
            var theme = themeKeys[idx];
            themeTabs.forEach(function (t) { t.classList.remove('active'); });
            themeTabs[idx].classList.add('active');
            previewImg.classList.add('fade-out');
            setTimeout(function () {
                previewImg.src = themeMap[theme];
                previewImg.alt = TEXT.themePreviewAlt.replace('%1', themeTabs[idx].textContent);
                previewImg.onload = function () {
                    previewImg.classList.remove('fade-out');
                };
            }, 300);
        }

        function resetThemeTimer() {
            if (themeTimer) clearInterval(themeTimer);
            themeTimer = setInterval(function () {
                switchTheme(currentThemeIdx + 1);
            }, 5000);
        }

        themeTabs.forEach(function (tab, i) {
            tab.addEventListener('click', function () {
                if (tab.classList.contains('active')) return;
                switchTheme(i);
                resetThemeTimer();
            });
        });

        // Start auto-advance
        resetThemeTimer();
    }

    // ----------------------------------------------------------
    // 10. Language switcher
    // ----------------------------------------------------------
    // languages.json (written by scripts/manual_i18n.py build) lists every
    // language and the pages it has. The switcher offers English and the
    // languages that have this page, and keeps the #section. Without the
    // file (a working copy without a build, or a page opened from disk)
    // nothing is added.
    (function languageSwitcher() {
        var navList = document.querySelector('.site-nav .nav-links');
        if (!navList || typeof fetch !== 'function') return;
        var page = window.location.pathname.split('/').pop() || 'index.html';
        fetch(I18N_ROOT + 'languages.json')
            .then(function (r) { return r.ok ? r.json() : Promise.reject(); })
            .then(function (data) {
                var english = data.english || { lang: 'en', name: 'English' };
                var entries = [{ folder: '', lang: english.lang, name: english.name }];
                (data.languages || []).forEach(function (l) {
                    if (l.folder && l.name && l.pages && l.pages.indexOf(page) !== -1) {
                        entries.push({ folder: l.folder, lang: l.lang, name: l.name });
                    }
                });
                var current = null;
                entries.forEach(function (e) { if (e.folder === I18N_LANG) current = e; });
                if (entries.length < 2 || !current) return;

                var tail = window.location.search + window.location.hash;
                var li = document.createElement('li');
                li.className = 'nav-dropdown nav-lang';
                var trigger = document.createElement('span');
                trigger.className = 'nav-dropdown-trigger';
                trigger.setAttribute('role', 'button');
                trigger.setAttribute('tabindex', '0');
                trigger.setAttribute('aria-expanded', 'false');
                trigger.setAttribute('aria-label', TEXT.languageLabel.replace('%1', current.name));
                trigger.textContent = '\uD83C\uDF10 ' + current.name + ' \u25BE';
                var menu = document.createElement('div');
                menu.className = 'nav-dropdown-menu';
                entries.forEach(function (e) {
                    var a = document.createElement('a');
                    a.href = I18N_ROOT + (e.folder ? e.folder + '/' : '') + page + tail;
                    a.textContent = e.name;
                    a.setAttribute('lang', e.lang);
                    a.setAttribute('hreflang', e.lang);
                    if (e === current) {
                        a.className = 'active';
                        a.setAttribute('aria-current', 'true');
                    }
                    menu.appendChild(a);
                });
                li.appendChild(trigger);
                li.appendChild(menu);
                navList.appendChild(li);

                // In the hamburger layout (site.css, max-width 860px) the list
                // is always shown: nothing to toggle, and aria-expanded says so.
                var phoneLayout = window.matchMedia ? window.matchMedia('(max-width: 860px)') : null;
                function alwaysShown() { return !!(phoneLayout && phoneLayout.matches); }
                function setOpen(open) {
                    var shown = alwaysShown();
                    li.classList.toggle('open', open && !shown);
                    trigger.setAttribute('aria-expanded', (open || shown) ? 'true' : 'false');
                }
                setOpen(false);
                if (phoneLayout) {
                    var onLayoutChange = function () { setOpen(false); };
                    if (phoneLayout.addEventListener) phoneLayout.addEventListener('change', onLayoutChange);
                    else if (phoneLayout.addListener) phoneLayout.addListener(onLayoutChange);
                }
                trigger.addEventListener('click', function (e) {
                    e.stopPropagation();
                    setOpen(!li.classList.contains('open'));
                });
                trigger.addEventListener('keydown', function (e) {
                    if (e.key === 'Enter' || e.key === ' ') {
                        e.preventDefault();
                        setOpen(!li.classList.contains('open'));
                    }
                });
                // Escape anywhere in the switcher closes it and returns to the trigger.
                li.addEventListener('keydown', function (e) {
                    if (e.key === 'Escape' && li.classList.contains('open')) {
                        setOpen(false);
                        trigger.focus();
                    }
                });
                // Tabbing out of the switcher closes it. A click elsewhere moves
                // focus to no element; the document click below closes it then.
                li.addEventListener('focusout', function (e) {
                    if (e.relatedTarget && !li.contains(e.relatedTarget)) setOpen(false);
                });
                document.addEventListener('click', function () { setOpen(false); });
            })
            .catch(function () { /* no languages.json: no switcher */ });
    })();

})();
