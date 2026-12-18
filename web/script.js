
document.addEventListener("DOMContentLoaded", function () {

    // =====================================
    // 1. ELEMEN HTML
    // =====================================

    const navItems = document.querySelectorAll(".nav-item");
    const pages = document.querySelectorAll(".page");

    const pageTitle = document.getElementById("pageTitle");

    const backendStatus =
        document.getElementById("backendStatus");

    const statusDot =
        document.getElementById("statusDot");

    const toast =
        document.getElementById("toast");

    // MOBILE NAVIGATION ELEMENTS
    const sidebar =
        document.getElementById("sidebar");

    const sidebarOverlay =
        document.getElementById("sidebarOverlay");

    const mobileMenuToggle =
        document.getElementById("mobileMenuToggle");

    const mobileMenuClose =
        document.getElementById("mobileMenuClose");

    const numberFormat = new Intl.NumberFormat("id-ID");

    const decimalFormat = new Intl.NumberFormat("id-ID", {
        minimumFractionDigits: 2,
        maximumFractionDigits: 2
    });


    // =====================================
    // 2. FUNGSI DASAR
    // =====================================

    function createElement(tag, className, text) {

        const element = document.createElement(tag);

        if (className) {
            element.className = className;
        }

        if (text !== undefined) {
            element.textContent = String(text);
        }

        return element;
    }


    function createSvgElement(
        tag,
        attributes = {},
        text = null
    ) {

        const namespace =
            "http://www.w3.org/2000/svg";

        const element = document.createElementNS(
            namespace,
            tag
        );

        Object.entries(attributes).forEach(
            function ([key, value]) {

                element.setAttribute(key, value);

            }
        );

        if (text !== null) {
            element.textContent = String(text);
        }

        return element;
    }


    function showToast(message) {

        if (!toast) {
            console.log(message);
            return;
        }

        toast.textContent = message;

        toast.classList.add("show");

        setTimeout(function () {

            toast.classList.remove("show");

        }, 3000);
    }


    function createMetric(label, value) {

        const metric = createElement(
            "div",
            "product-metric"
        );

        metric.appendChild(
            createElement("span", "", label)
        );

        metric.appendChild(
            createElement("strong", "", value)
        );

        return metric;
    }


    function formatBenchmarkTime(value) {

        return Number(value).toLocaleString("id-ID", {
            minimumFractionDigits: 3,
            maximumFractionDigits: 3
        });
    }


    // =====================================
    // 3. NAVIGASI WEBSITE
    // =====================================

    // =====================================
    // MOBILE SIDEBAR CONTROLS
    // =====================================

    function openMobileMenu() {

        if (!sidebar) return;

        sidebar.classList.add("is-open");

        if (sidebarOverlay) {
            sidebarOverlay.classList.add("is-visible");
        }

        document.body.classList.add("mobile-menu-open");

        if (mobileMenuToggle) {
            mobileMenuToggle.setAttribute(
                "aria-expanded",
                "true"
            );
        }
    }


    function closeMobileMenu() {

        if (sidebar) {
            sidebar.classList.remove("is-open");
        }

        if (sidebarOverlay) {
            sidebarOverlay.classList.remove("is-visible");
        }

        document.body.classList.remove("mobile-menu-open");

        if (mobileMenuToggle) {
            mobileMenuToggle.setAttribute(
                "aria-expanded",
                "false"
            );
        }
    }


    // Tombol hamburger
    if (mobileMenuToggle) {

        mobileMenuToggle.addEventListener(
            "click",
            function () {

                if (
                    sidebar &&
                    sidebar.classList.contains("is-open")
                ) {
                    closeMobileMenu();
                } else {
                    openMobileMenu();
                }

            }
        );

    }


    // Tombol X
    if (mobileMenuClose) {

        mobileMenuClose.addEventListener(
            "click",
            closeMobileMenu
        );

    }


    // Klik area luar sidebar
    if (sidebarOverlay) {

        sidebarOverlay.addEventListener(
            "click",
            closeMobileMenu
        );

    }


    // Tombol Escape
    document.addEventListener(
        "keydown",
        function (event) {

            if (event.key === "Escape") {
                closeMobileMenu();
            }

        }
    );


    // Navigasi halaman
    navItems.forEach(function (item) {

        item.addEventListener("click", function () {

            const targetPage = item.dataset.page;

            navItems.forEach(function (nav) {

                nav.classList.remove("active");

            });

            pages.forEach(function (page) {

                page.classList.remove("active");

            });

            item.classList.add("active");

            const selectedPage =
                document.getElementById(targetPage);

            if (selectedPage) {

                selectedPage.classList.add("active");

                if (pageTitle) {

                    pageTitle.textContent =
                        item.textContent.trim();

                }
            }

            // Tutup drawer setelah halaman dipilih
            closeMobileMenu();

            // Memuat benchmark saat menu dibuka
            if (targetPage === "benchmark") {

                loadBenchmark();

            }

        });

    });


    // =====================================
    // 4. DASHBOARD API
    // =====================================

    function setDashboardValue(id, value) {

        const element = document.getElementById(id);

        if (element) {
            element.textContent = value;
        }
    }


    async function checkBackend() {

        try {

            const response = await fetch("/api/health");

            if (!response.ok) {

                throw new Error(
                    "Backend tidak merespons."
                );

            }

            const message = await response.text();

            if (!message.includes("API is running")) {

                throw new Error(
                    "Respons backend tidak sesuai."
                );

            }

            if (backendStatus) {

                backendStatus.textContent =
                    "Backend Connected";

            }

            if (statusDot) {

                statusDot.classList.remove("offline");

                statusDot.classList.add("online");

            }

            console.log(
                "Backend C++ berhasil terhubung."
            );

            return true;

        }
        catch (error) {

            if (backendStatus) {

                backendStatus.textContent =
                    "Backend Offline";

            }

            if (statusDot) {

                statusDot.classList.remove("online");

                statusDot.classList.add("offline");

            }

            console.error(
                "Backend error:",
                error
            );

            return false;

        }
    }


    async function loadDashboard() {

        try {

            const response = await fetch("/api/dashboard");

            if (!response.ok) {

                throw new Error(
                    "Gagal mengambil data dashboard."
                );

            }

            const data = await response.json();

            setDashboardValue(
                "totalProducts",
                numberFormat.format(data.totalProducts)
            );

            setDashboardValue(
                "eligibleProducts",
                numberFormat.format(data.eligibleProducts)
            );

            setDashboardValue(
                "viralProducts",
                numberFormat.format(data.viralProducts)
            );

            setDashboardValue(
                "categoriesCount",
                numberFormat.format(data.categoriesCount)
            );

            setDashboardValue(
                "ratingWeight",
                (data.ratingWeight * 100) + "%"
            );

            setDashboardValue(
                "reviewWeight",
                (data.reviewWeight * 100) + "%"
            );

            setDashboardValue(
                "minGrowth",
                (data.minGrowth * 100) + "%"
            );

            setDashboardValue(
                "maxGrowth",
                (data.maxGrowth * 100) + "%"
            );

            setDashboardValue(
                "viralThreshold",
                Number(data.viralThreshold).toFixed(8)
            );

            console.log(
                "Dashboard berhasil dimuat."
            );

        }
        catch (error) {

            console.error(
                "Dashboard API:",
                error
            );

            showToast("Gagal memuat dashboard.");

        }
    }


    // =====================================
    // 5. PRODUCTS API
    // =====================================

    const productSearch =
        document.getElementById("productSearch");

    const searchButton =
        document.getElementById("searchButton");

    const productResult =
        document.getElementById("productResult");


    function showEmptyResult(title, description) {

        if (!productResult) {
            return;
        }

        productResult.replaceChildren();

        productResult.className = "empty-state";

        productResult.appendChild(
            createElement("div", "empty-icon", "⌕")
        );

        productResult.appendChild(
            createElement("h3", "", title)
        );

        productResult.appendChild(
            createElement("p", "", description)
        );
    }


    function createProductCard(product) {

        const card = createElement(
            "article",
            "product-result-card"
        );

        const heading = createElement(
            "div",
            "product-card-heading"
        );

        const identity = createElement(
            "div",
            "product-identity"
        );

        identity.appendChild(
            createElement(
                "h3",
                "",
                product.title
            )
        );

        identity.appendChild(
            createElement(
                "p",
                "product-asin",
                "ASIN: " + product.asin
            )
        );

        const status = createElement(
            "span",
            "product-status",
            product.isViral
                ? "Viral Product"
                : (
                    product.eligible
                        ? "Belum Viral"
                        : "Tidak Layak Analisis"
                )
        );

        status.classList.add(
            product.isViral
                ? "viral"
                : "not-viral"
        );

        heading.appendChild(identity);

        heading.appendChild(status);

        card.appendChild(heading);

        card.appendChild(
            createElement(
                "p",
                "product-category",
                "Kategori: " + product.categoryName
            )
        );

        const metrics = createElement(
            "div",
            "product-metrics"
        );

        const popularity =
            product.popularityScore === null
                ? "-"
                : Number(product.popularityScore).toFixed(4);

        const growth =
            product.growthRate === null
                ? "-"
                : (
                    Number(product.growthRate) * 100
                ).toFixed(2) + "%";

        metrics.appendChild(
            createMetric(
                "Rating",
                Number(product.rating).toFixed(1) + " / 5"
            )
        );

        metrics.appendChild(
            createMetric(
                "Reviews",
                numberFormat.format(product.reviews)
            )
        );

        metrics.appendChild(
            createMetric(
                "Harga",
                "$" + Number(product.price).toFixed(2)
            )
        );

        metrics.appendChild(
            createMetric(
                "Pembelian/Bln",
                numberFormat.format(product.boughtInLastMonth)
            )
        );

        metrics.appendChild(
            createMetric(
                "Popularity Score",
                popularity
            )
        );

        metrics.appendChild(
            createMetric(
                "Growth Rate",
                growth
            )
        );

        card.appendChild(metrics);

        return card;
    }


    function renderProducts(data) {

        productResult.replaceChildren();

        productResult.className = "product-results";

        if (
            !data.results ||
            data.results.length === 0
        ) {

            showEmptyResult(
                "Produk Tidak Ditemukan",
                "Tidak ada produk yang cocok dengan kata kunci."
            );

            return;
        }

        productResult.appendChild(
            createElement(
                "p",
                "search-summary",
                "Ditemukan " + data.count +
                " hasil untuk \"" + data.query + "\""
            )
        );

        data.results.forEach(function (product) {

            productResult.appendChild(
                createProductCard(product)
            );

        });
    }


    async function searchProducts() {

        const query = productSearch.value.trim();

        if (query === "") {

            showToast(
                "Masukkan ASIN atau nama produk."
            );

            return;
        }

        searchButton.disabled = true;

        searchButton.textContent = "Mencari...";

        showEmptyResult(
            "Sedang Mencari Produk",
            "Backend C++ sedang memproses pencarian."
        );

        try {

            const url =
                "/api/products?q=" +
                encodeURIComponent(query);

            const response = await fetch(url);

            const data = await response.json();

            if (!response.ok) {

                throw new Error(
                    data.error || "Pencarian produk gagal."
                );

            }

            renderProducts(data);

            showToast(
                "Pencarian produk berhasil."
            );

        }
        catch (error) {

            console.error(
                "Products API:",
                error
            );

            showEmptyResult(
                "Terjadi Kesalahan",
                error.message
            );

            showToast(
                "Gagal mengambil data produk."
            );

        }
        finally {

            searchButton.disabled = false;

            searchButton.textContent =
                "Cari Produk";

        }
    }


    if (searchButton && productSearch) {

        searchButton.addEventListener(
            "click",
            searchProducts
        );

        productSearch.addEventListener(
            "keydown",
            function (event) {

                if (event.key === "Enter") {
                    searchProducts();
                }

            }
        );

    }


    // =====================================
    // 6. FUNGSI MEMBUAT PANEL GRAFIK
    // =====================================

    function createChartSection(
        title,
        description,
        svg
    ) {

        const section = createElement(
            "div",
            "chart-panel"
        );

        section.appendChild(
            createElement("h3", "", title)
        );

        section.appendChild(
            createElement(
                "p",
                "chart-description",
                description
            )
        );

        const wrapper = createElement(
            "div",
            "chart-container"
        );

        wrapper.appendChild(svg);

        section.appendChild(wrapper);

        return section;
    }


    // =====================================
    // 7. GRAFIK PERTUMBUHAN BULANAN
    // =====================================

    function createMonthlyProjectionChart(data) {

        const rows = data.monthlySeries || [];

        const values = rows.map(function (item) {

            return Number(item.fastIterative);

        });

        if (
            rows.length === 0 ||
            values.some(function (value) {

                return (
                    !Number.isFinite(value) ||
                    value < 0
                );

            })
        ) {

            return createElement(
                "p",
                "",
                "Data grafik tidak tersedia."
            );

        }

        const width = 900;
        const height = 340;

        const left = 85;
        const right = 35;
        const top = 25;
        const bottom = 65;

        const plotWidth = width - left - right;

        const plotHeight = height - top - bottom;

        const minimumValue = 0;

        const maximumValue = Math.max(...values, 1);

        const upperValue = maximumValue * 1.12;

        function getX(index) {

            if (rows.length === 1) {

                return left + plotWidth / 2;

            }

            return left +
                (
                    index / (rows.length - 1)
                ) * plotWidth;

        }

        function getY(value) {

            return top +
                (
                    (upperValue - value) /
                    (upperValue - minimumValue)
                ) * plotHeight;

        }

        const svg = createSvgElement(
            "svg",
            {
                viewBox: `0 0 ${width} ${height}`,
                width: "100%",
                role: "img",
                "aria-label": "Grafik proyeksi pembelian bulanan"
            }
        );

        // Grid horizontal
        for (let i = 0; i <= 4; i++) {

            const value = upperValue * i / 4;

            const y = getY(value);

            svg.appendChild(
                createSvgElement(
                    "line",
                    {
                        x1: left,
                        y1: y,
                        x2: width - right,
                        y2: y,
                        stroke: "#e5ebe7",
                        "stroke-width": 1
                    }
                )
            );

            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: left - 12,
                        y: y + 4,
                        "text-anchor": "end",
                        fill: "#78867f",
                        "font-size": 11
                    },
                    Math.round(value).toLocaleString("id-ID")
                )
            );

        }

        // Garis sumbu X
        svg.appendChild(
            createSvgElement(
                "line",
                {
                    x1: left,
                    y1: top + plotHeight,
                    x2: width - right,
                    y2: top + plotHeight,
                    stroke: "#aab8af",
                    "stroke-width": 1.2
                }
            )
        );

        // Garis grafik
        const points = rows.map(
            function (item, index) {

                return (
                    getX(index) +
                    "," +
                    getY(Number(item.fastIterative))
                );

            }
        ).join(" ");

        svg.appendChild(
            createSvgElement(
                "polyline",
                {
                    points: points,
                    fill: "none",
                    stroke: "#176b50",
                    "stroke-width": 3,
                    "stroke-linecap": "round",
                    "stroke-linejoin": "round"
                }
            )
        );

        const labelStep = Math.max(
            1,
            Math.ceil((rows.length - 1) / 8)
        );

        const labelIndices = new Set();

        for (
            let i = 0;
            i < rows.length;
            i += labelStep
        ) {

            labelIndices.add(i);

        }

        labelIndices.add(rows.length - 1);

        rows.forEach(function (item, index) {

            const x = getX(index);

            const value = Number(item.fastIterative);

            const y = getY(value);

            const circle = createSvgElement(
                "circle",
                {
                    cx: x,
                    cy: y,
                    r: 4,
                    fill: "#176b50",
                    stroke: "#ffffff",
                    "stroke-width": 2
                }
            );

            circle.appendChild(
                createSvgElement(
                    "title",
                    {},
                    `Bulan ${item.month}: ${
                        decimalFormat.format(value)
                    } pembelian`
                )
            );

            svg.appendChild(circle);

            if (labelIndices.has(index)) {

                svg.appendChild(
                    createSvgElement(
                        "text",
                        {
                            x: x,
                            y: top + plotHeight + 23,
                            "text-anchor": "middle",
                            fill: "#78867f",
                            "font-size": 11
                        },
                        item.month
                    )
                );

            }

        });

        svg.appendChild(
            createSvgElement(
                "text",
                {
                    x: left + plotWidth / 2,
                    y: height - 12,
                    "text-anchor": "middle",
                    fill: "#52665b",
                    "font-size": 12,
                    "font-weight": 600
                },
                "Periode (Bulan)"
            )
        );

        return svg;
    }


    // =====================================
    // 8. GRAFIK PERBANDINGAN ALGORITMA
    // =====================================

    function createAlgorithmComparisonChart(data) {

        const results = data.finalResults;

        const algorithms = [

            {
                key: "naiveIterative",
                name: "Naive Iteratif",
                color: "#d28a57"
            },

            {
                key: "naiveRecursive",
                name: "Naive Rekursif",
                color: "#d9a16e"
            },

            {
                key: "fastIterative",
                name: "Fast Iteratif",
                color: "#267c5e"
            },

            {
                key: "fastRecursive",
                name: "Fast Rekursif",
                color: "#60a98a"
            }

        ];

        const values = algorithms.map(
            function (algorithm) {

                return Number(results[algorithm.key]);

            }
        );

        if (
            values.some(function (value) {

                return (
                    !Number.isFinite(value) ||
                    value < 0
                );

            })
        ) {

            return createElement(
                "p",
                "",
                "Data perbandingan algoritma tidak valid."
            );

        }

        const width = 900;
        const height = 340;

        const left = 85;
        const right = 35;
        const top = 25;
        const bottom = 75;

        const plotWidth = width - left - right;

        const plotHeight = height - top - bottom;

        const maximumValue = Math.max(...values, 1);

        const upperValue = maximumValue * 1.15;

        const svg = createSvgElement(
            "svg",
            {
                viewBox: `0 0 ${width} ${height}`,
                width: "100%",
                role: "img",
                "aria-label": "Grafik perbandingan empat algoritma"
            }
        );

        // Grid
        for (let i = 0; i <= 4; i++) {

            const value = upperValue * i / 4;

            const y =
                top + plotHeight -
                (value / upperValue) * plotHeight;

            svg.appendChild(
                createSvgElement(
                    "line",
                    {
                        x1: left,
                        y1: y,
                        x2: width - right,
                        y2: y,
                        stroke: "#e5ebe7",
                        "stroke-width": 1
                    }
                )
            );

            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: left - 12,
                        y: y + 4,
                        "text-anchor": "end",
                        fill: "#78867f",
                        "font-size": 11
                    },
                    Math.round(value).toLocaleString("id-ID")
                )
            );

        }

        const slotWidth =
            plotWidth / algorithms.length;

        const barWidth = Math.min(
            110,
            slotWidth * 0.55
        );

        // Batang setiap algoritma
        algorithms.forEach(function (algorithm, index) {

            const value = Number(results[algorithm.key]);

            const barHeight =
                (value / upperValue) * plotHeight;

            const x =
                left +
                index * slotWidth +
                (slotWidth - barWidth) / 2;

            const y =
                top + plotHeight - barHeight;

            const rect = createSvgElement(
                "rect",
                {
                    x: x,
                    y: y,
                    width: barWidth,
                    height: barHeight,
                    rx: 6,
                    fill: algorithm.color
                }
            );

            rect.appendChild(
                createSvgElement(
                    "title",
                    {},
                    `${algorithm.name}: ${
                        decimalFormat.format(value)
                    } pembelian`
                )
            );

            svg.appendChild(rect);

            // Angka di atas batang
            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: x + barWidth / 2,
                        y: Math.max(top + 12, y - 10),
                        "text-anchor": "middle",
                        fill: "#34483c",
                        "font-size": 11,
                        "font-weight": 700
                    },
                    decimalFormat.format(value)
                )
            );

            // Nama algoritma
            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: x + barWidth / 2,
                        y: top + plotHeight + 25,
                        "text-anchor": "middle",
                        fill: "#52665b",
                        "font-size": 11,
                        "font-weight": 600
                    },
                    algorithm.name
                )
            );

        });

        svg.appendChild(
            createSvgElement(
                "text",
                {
                    x: left + plotWidth / 2,
                    y: height - 12,
                    "text-anchor": "middle",
                    fill: "#52665b",
                    "font-size": 12,
                    "font-weight": 600
                },
                "Implementasi Algoritma"
            )
        );

        return svg;
    }


    // =====================================
    // 9. PROJECTION TABLE
    // =====================================

    function createProjectionTable(data) {

        const wrapper = createElement(
            "div",
            "projection-table-wrapper"
        );

        const table = createElement(
            "table",
            "projection-table"
        );

        const header = createElement("thead");

        const headerRow = createElement("tr");

        const columns = [

            "Bulan",
            "Naive Iteratif",
            "Naive Rekursif",
            "Fast Iteratif",
            "Fast Rekursif"

        ];

        columns.forEach(function (column) {

            headerRow.appendChild(
                createElement("th", "", column)
            );

        });

        header.appendChild(headerRow);

        const body = createElement("tbody");

        data.monthlySeries.forEach(function (item) {

            const row = createElement("tr");

            row.appendChild(
                createElement("td", "", item.month)
            );

            row.appendChild(
                createElement(
                    "td",
                    "",
                    decimalFormat.format(item.naiveIterative)
                )
            );

            row.appendChild(
                createElement(
                    "td",
                    "",
                    decimalFormat.format(item.naiveRecursive)
                )
            );

            row.appendChild(
                createElement(
                    "td",
                    "",
                    decimalFormat.format(item.fastIterative)
                )
            );

            row.appendChild(
                createElement(
                    "td",
                    "",
                    decimalFormat.format(item.fastRecursive)
                )
            );

            body.appendChild(row);

        });

        table.appendChild(header);

        table.appendChild(body);

        wrapper.appendChild(table);

        return wrapper;
    }


    // =====================================
    // 10. MENAMPILKAN HASIL PROYEKSI
    // =====================================

    function renderProjection(data) {

        projectionResult.replaceChildren();

        projectionResult.className =
            "projection-output";

        // Informasi produk
        const productCard = createElement(
            "div",
            "projection-product"
        );

        productCard.appendChild(
            createElement(
                "span",
                "eyebrow",
                "VIRAL PRODUCT"
            )
        );

        productCard.appendChild(
            createElement(
                "h3",
                "",
                data.product.title
            )
        );

        productCard.appendChild(
            createElement(
                "p",
                "product-asin",
                "ASIN: " + data.product.asin
            )
        );

        projectionResult.appendChild(productCard);


        // Ringkasan model
        const summary = createElement(
            "div",
            "projection-summary"
        );

        summary.appendChild(
            createMetric(
                "Pembelian Awal",
                numberFormat.format(data.baseSales)
            )
        );

        summary.appendChild(
            createMetric(
                "Popularity Score",
                Number(data.popularityScore).toFixed(4)
            )
        );

        summary.appendChild(
            createMetric(
                "Growth Rate",
                (
                    Number(data.growthRate) * 100
                ).toFixed(2) + "%"
            )
        );

        summary.appendChild(
            createMetric(
                "Periode Proyeksi",
                data.periodMonths + " bulan"
            )
        );

        projectionResult.appendChild(summary);


        // Perbandingan empat algoritma
        projectionResult.appendChild(
            createElement(
                "h3",
                "projection-section-title",
                "Perbandingan Hasil Empat Algoritma"
            )
        );

        const comparison = createElement(
            "div",
            "projection-grid"
        );

        const algorithms = [

            {
                key: "naiveIterative",
                name: "Naive Iteratif",
                complexity: "O(n)"
            },

            {
                key: "naiveRecursive",
                name: "Naive Rekursif",
                complexity: "O(n)"
            },

            {
                key: "fastIterative",
                name: "Fast Iteratif",
                complexity: "O(log n)"
            },

            {
                key: "fastRecursive",
                name: "Fast Rekursif",
                complexity: "O(log n)"
            }

        ];

        algorithms.forEach(function (algorithm) {

            const card = createElement(
                "div",
                "projection-algorithm-card"
            );

            card.appendChild(
                createElement(
                    "span",
                    "algorithm-type",
                    algorithm.complexity
                )
            );

            card.appendChild(
                createElement(
                    "h4",
                    "",
                    algorithm.name
                )
            );

            card.appendChild(
                createElement(
                    "strong",
                    "projection-value",
                    decimalFormat.format(
                        data.finalResults[algorithm.key]
                    )
                )
            );

            card.appendChild(
                createElement(
                    "small",
                    "",
                    "Estimasi pembelian"
                )
            );

            if (
                data.selectedAlgorithm === algorithm.key
            ) {

                card.classList.add(
                    "selected-algorithm"
                );

                card.appendChild(
                    createElement(
                        "span",
                        "selected-label",
                        "Algoritma Dipilih"
                    )
                );

            }

            comparison.appendChild(card);

        });

        projectionResult.appendChild(comparison);


        // Grafik pertumbuhan
        projectionResult.appendChild(
            createChartSection(
                "Sales Growth Trend",
                "Perkembangan estimasi pembelian dari bulan 0 hingga bulan terakhir.",
                createMonthlyProjectionChart(data)
            )
        );


        // Grafik perbandingan
        projectionResult.appendChild(
            createChartSection(
                "Algorithm Result Comparison",
                "Perbandingan hasil akhir estimasi pembelian dari empat algoritma.",
                createAlgorithmComparisonChart(data)
            )
        );


        // Tabel bulanan
        projectionResult.appendChild(
            createElement(
                "h3",
                "projection-section-title",
                "Proyeksi Pembelian Setiap Bulan"
            )
        );

        projectionResult.appendChild(
            createProjectionTable(data)
        );

        projectionResult.appendChild(
            createElement(
                "p",
                "projection-note",
                "Semua hasil dihitung oleh backend C++ menggunakan empat implementasi algoritma perpangkatan."
            )
        );
    }


    // =====================================
    // 11. SALES PROJECTION API
    // =====================================

    const simulationAsin =
        document.getElementById("simulationAsin");

    const simulationPeriod =
        document.getElementById("simulationPeriod");

    const simulationAlgorithm =
        document.getElementById("simulationAlgorithm");

    const projectionButton =
        document.getElementById("projectionButton");

    const projectionResult =
        document.getElementById("projectionResult");

    const simulationNotice =
        document.getElementById("simulationNotice");


    async function runProjection() {

        const asin = simulationAsin.value.trim();

        const periode = simulationPeriod.value;

        const algoritma = simulationAlgorithm.value;

        if (asin === "") {

            showToast(
                "Masukkan ASIN produk terlebih dahulu."
            );

            return;
        }

        if (
            periode === "" ||
            !Number.isInteger(Number(periode)) ||
            Number(periode) < 0 ||
            Number(periode) > 120
        ) {

            showToast(
                "Periode harus berupa angka antara 0 sampai 120."
            );

            return;
        }

        projectionButton.disabled = true;

        projectionButton.textContent = "Menghitung...";

        simulationNotice.textContent =
            "Sedang menghitung proyeksi menggunakan algoritma C++...";

        projectionResult.replaceChildren();

        projectionResult.className = "empty-state";

        projectionResult.appendChild(
            createElement(
                "h3",
                "",
                "Menghitung Proyeksi..."
            )
        );

        projectionResult.appendChild(
            createElement(
                "p",
                "",
                "Backend sedang memproses empat algoritma."
            )
        );

        try {

            const parameters = new URLSearchParams({

                asin: asin,
                months: periode,
                algorithm: algoritma

            });

            const response = await fetch(
                "/api/projection?" +
                parameters.toString()
            );

            const data = await response.json();

            if (!response.ok) {

                throw new Error(
                    data.error || "Simulasi gagal dijalankan."
                );

            }

            renderProjection(data);

            simulationNotice.textContent =
                "Simulasi berhasil dihitung oleh backend C++.";

            showToast(
                "Proyeksi penjualan berhasil dihitung."
            );

        }
        catch (error) {

            console.error(
                "Projection API:",
                error
            );

            projectionResult.replaceChildren();

            projectionResult.className = "empty-state";

            projectionResult.appendChild(
                createElement("div", "empty-icon", "!")
            );

            projectionResult.appendChild(
                createElement("h3", "", "Simulasi Gagal")
            );

            projectionResult.appendChild(
                createElement("p", "", error.message)
            );

            simulationNotice.textContent =
                "Periksa ASIN produk dan koneksi backend.";

            showToast(error.message);

        }
        finally {

            projectionButton.disabled = false;

            projectionButton.textContent =
                "Hitung Proyeksi";

        }
    }


    if (projectionButton) {

        projectionButton.addEventListener(
            "click",
            runProjection
        );

    }


    // =====================================
    // 12. BENCHMARK API
    // =====================================

    const benchmarkReloadButton =
        document.getElementById("benchmarkReloadButton");

    const benchmarkStatus =
        document.getElementById("benchmarkStatus");

    const benchmarkContent =
        document.getElementById("benchmarkContent");

    let benchmarkLoaded = false;


    // =====================================
    // 13. KARTU RINGKASAN BENCHMARK
    // =====================================

    function createBenchmarkStat(
        label,
        value,
        description
    ) {

        const card = createElement(
            "div",
            "benchmark-stat-card"
        );

        card.appendChild(
            createElement(
                "span",
                "",
                label
            )
        );

        card.appendChild(
            createElement(
                "strong",
                "",
                value
            )
        );

        card.appendChild(
            createElement(
                "small",
                "",
                description
            )
        );

        return card;
    }


    // =====================================
    // 14. GRAFIK LOGARITMIK BENCHMARK
    // =====================================

    function createBenchmarkLogChart(
        rows,
        series,
        xKey,
        xAxisTitle,
        yAxisTitle,
        chartDescription,
        referenceValue = null
    ) {

        const width = 940;
        const height = 390;

        const left = 95;
        const right = 35;
        const top = 30;
        const bottom = 75;

        const plotWidth = width - left - right;

        const plotHeight = height - top - bottom;

        const xValues = rows.map(function (row) {

            return Number(row[xKey]);

        });

        const yValues = [];

        rows.forEach(function (row) {

            series.forEach(function (item) {

                yValues.push(
                    Number(row[item.key])
                );

            });

        });

        const invalidData =
            rows.length === 0 ||

            xValues.some(function (value) {

                return (
                    !Number.isFinite(value) ||
                    value <= 0
                );

            }) ||

            yValues.some(function (value) {

                return (
                    !Number.isFinite(value) ||
                    value <= 0
                );

            });

        if (invalidData) {

            return createElement(
                "p",
                "",
                "Data tidak valid untuk grafik logaritmik."
            );

        }


        // Batas sumbu X
        const minimumX = Math.min(...xValues);

        const maximumX = Math.max(...xValues);

        let minimumLogX = Math.floor(
            Math.log10(minimumX)
        );

        let maximumLogX = Math.ceil(
            Math.log10(maximumX)
        );

        if (minimumLogX === maximumLogX) {
            maximumLogX++;
        }


        // Batas sumbu Y
        const minimumY = Math.min(...yValues);

        const maximumY = Math.max(...yValues);

        let minimumLogY = Math.floor(
            Math.log10(minimumY)
        );

        let maximumLogY = Math.ceil(
            Math.log10(maximumY)
        );

        if (minimumLogY === maximumLogY) {
            maximumLogY++;
        }


        // Posisi X
        function getX(value) {

            return left +

                (
                    (
                        Math.log10(value) -
                        minimumLogX
                    ) /
                    (
                        maximumLogX -
                        minimumLogX
                    )
                ) * plotWidth;

        }


        // Posisi Y
        function getY(value) {

            return top +

                (
                    (
                        maximumLogY -
                        Math.log10(value)
                    ) /
                    (
                        maximumLogY -
                        minimumLogY
                    )
                ) * plotHeight;

        }


        const svg = createSvgElement(
            "svg",
            {
                viewBox: `0 0 ${width} ${height}`,
                width: "100%",
                role: "img",
                "aria-label": chartDescription
            }
        );


        // Grid sumbu Y
        for (
            let exponent = minimumLogY;
            exponent <= maximumLogY;
            exponent++
        ) {

            const value = Math.pow(10, exponent);

            const y = getY(value);

            svg.appendChild(
                createSvgElement(
                    "line",
                    {
                        x1: left,
                        y1: y,
                        x2: width - right,
                        y2: y,
                        stroke: "#e5ebe7",
                        "stroke-width": 1
                    }
                )
            );

            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: left - 12,
                        y: y + 4,
                        "text-anchor": "end",
                        fill: "#78867f",
                        "font-size": 11
                    },
                    numberFormat.format(value)
                )
            );

        }


        // Grid sumbu X
        for (
            let exponent = minimumLogX;
            exponent <= maximumLogX;
            exponent++
        ) {

            const value = Math.pow(10, exponent);

            const x = getX(value);

            svg.appendChild(
                createSvgElement(
                    "line",
                    {
                        x1: x,
                        y1: top,
                        x2: x,
                        y2: top + plotHeight,
                        stroke: "#e5ebe7",
                        "stroke-width": 1
                    }
                )
            );

            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: x,
                        y: top + plotHeight + 23,
                        "text-anchor": "middle",
                        fill: "#78867f",
                        "font-size": 11
                    },
                    numberFormat.format(value)
                )
            );

        }


        // Garis referensi speedup 1x
        if (
            referenceValue !== null &&
            referenceValue > 0 &&
            referenceValue >= Math.pow(10, minimumLogY) &&
            referenceValue <= Math.pow(10, maximumLogY)
        ) {

            const y = getY(referenceValue);

            svg.appendChild(
                createSvgElement(
                    "line",
                    {
                        x1: left,
                        y1: y,
                        x2: width - right,
                        y2: y,
                        stroke: "#9b7b45",
                        "stroke-width": 1.5,
                        "stroke-dasharray": "7 5"
                    }
                )
            );

            svg.appendChild(
                createSvgElement(
                    "text",
                    {
                        x: width - right - 5,
                        y: y - 7,
                        "text-anchor": "end",
                        fill: "#92703e",
                        "font-size": 10
                    },
                    "Referensi 1x"
                )
            );

        }


        // Garis setiap algoritma
        series.forEach(function (item) {

            const points = rows.map(
                function (row) {

                    return (
                        getX(Number(row[xKey])) +
                        "," +
                        getY(Number(row[item.key]))
                    );

                }
            ).join(" ");

            svg.appendChild(
                createSvgElement(
                    "polyline",
                    {
                        points: points,
                        fill: "none",
                        stroke: item.color,
                        "stroke-width": 2.8,
                        "stroke-linecap": "round",
                        "stroke-linejoin": "round"
                    }
                )
            );


            // Titik dan tooltip
            rows.forEach(function (row) {

                const value = Number(row[item.key]);

                const circle = createSvgElement(
                    "circle",
                    {
                        cx: getX(Number(row[xKey])),
                        cy: getY(value),
                        r: 4,
                        fill: item.color,
                        stroke: "#ffffff",
                        "stroke-width": 1.5
                    }
                );

                circle.appendChild(
                    createSvgElement(
                        "title",
                        {},
                        `${item.name} | Eksponen: ${
                            row[xKey]
                        } | Runtime: ${
                            formatBenchmarkTime(value)
                        } ns`
                    )
                );

                svg.appendChild(circle);

            });

        });


        // Label sumbu X
        svg.appendChild(
            createSvgElement(
                "text",
                {
                    x: left + plotWidth / 2,
                    y: height - 15,
                    "text-anchor": "middle",
                    fill: "#52665b",
                    "font-size": 12,
                    "font-weight": 600
                },
                xAxisTitle
            )
        );


        // Label sumbu Y
        svg.appendChild(
            createSvgElement(
                "text",
                {
                    transform:
                        `translate(20 ${
                            top + plotHeight / 2
                        }) rotate(-90)`,
                    "text-anchor": "middle",
                    fill: "#52665b",
                    "font-size": 12,
                    "font-weight": 600
                },
                yAxisTitle
            )
        );

        return svg;
    }


    // =====================================
    // 15. LEGENDA BENCHMARK
    // =====================================

    function createBenchmarkLegend(series) {

        const legend = createElement(
            "div",
            "benchmark-legend"
        );

        series.forEach(function (item) {

            const entry = createElement(
                "div",
                "benchmark-legend-item"
            );

            const swatch = createElement(
                "span",
                "benchmark-legend-swatch"
            );

            swatch.style.backgroundColor =
                item.color;

            entry.appendChild(swatch);

            entry.appendChild(
                createElement(
                    "span",
                    "",
                    item.name
                )
            );

            legend.appendChild(entry);

        });

        return legend;
    }


    // =====================================
    // 16. PANEL GRAFIK BENCHMARK
    // =====================================

    function createBenchmarkChartPanel(
        title,
        description,
        svg,
        series
    ) {

        const panel = createElement(
            "div",
            "benchmark-chart-panel"
        );

        panel.appendChild(
            createElement(
                "h3",
                "",
                title
            )
        );

        panel.appendChild(
            createElement(
                "p",
                "chart-description",
                description
            )
        );

        const wrapper = createElement(
            "div",
            "benchmark-chart-container"
        );

        wrapper.appendChild(svg);

        panel.appendChild(wrapper);

        panel.appendChild(
            createBenchmarkLegend(series)
        );

        return panel;
    }


    // =====================================
    // 17. TABEL BENCHMARK
    // =====================================

    function createBenchmarkTable(rows) {

        const wrapper = createElement(
            "div",
            "benchmark-table-wrapper"
        );

        const table = createElement(
            "table",
            "benchmark-table"
        );

        const header = createElement("thead");

        const headerRow = createElement("tr");

        const columns = [

            "Eksponen",
            "Naive Iteratif (ns)",
            "Naive Rekursif (ns)",
            "Fast Iteratif (ns)",
            "Fast Rekursif (ns)",
            "Speedup Iteratif",
            "Speedup Rekursif"

        ];

        columns.forEach(function (column) {

            headerRow.appendChild(
                createElement(
                    "th",
                    "",
                    column
                )
            );

        });

        header.appendChild(headerRow);

        const body = createElement("tbody");

        rows.forEach(function (row) {

            const tr = createElement("tr");

            const speedupIteratif =
                Number(row.naiveIterative) /
                Number(row.fastIterative);

            const speedupRekursif =
                Number(row.naiveRecursive) /
                Number(row.fastRecursive);

            const values = [

                numberFormat.format(row.exponent),

                formatBenchmarkTime(row.naiveIterative),

                formatBenchmarkTime(row.naiveRecursive),

                formatBenchmarkTime(row.fastIterative),

                formatBenchmarkTime(row.fastRecursive),

                decimalFormat.format(speedupIteratif) + "x",

                decimalFormat.format(speedupRekursif) + "x"

            ];

            values.forEach(function (value, index) {

                const cell = createElement(
                    "td",
                    index >= 5
                        ? "benchmark-speedup-cell"
                        : "",
                    value
                );

                tr.appendChild(cell);

            });

            body.appendChild(tr);

        });

        table.appendChild(header);

        table.appendChild(body);

        wrapper.appendChild(table);

        return wrapper;
    }


    // =====================================
    // 18. MENAMPILKAN BENCHMARK
    // =====================================

    function renderBenchmark(data) {

        const rows = data.data.slice().sort(
            function (a, b) {

                return Number(a.exponent) -
                    Number(b.exponent);

            }
        );

        if (rows.length === 0) {

            throw new Error(
                "Data benchmark tidak tersedia."
            );

        }

        const lastRow = rows[rows.length - 1];

        const speedupIteratif =
            Number(lastRow.naiveIterative) /
            Number(lastRow.fastIterative);

        const speedupRekursif =
            Number(lastRow.naiveRecursive) /
            Number(lastRow.fastRecursive);

        benchmarkContent.replaceChildren();


        // =================================
        // RINGKASAN EKSPERIMEN
        // =================================

        const summary = createElement(
            "div",
            "benchmark-summary-grid"
        );

        summary.appendChild(
            createBenchmarkStat(
                "Total Experiments",
                numberFormat.format(rows.length),
                "Jumlah ukuran eksponen yang diuji"
            )
        );

        summary.appendChild(
            createBenchmarkStat(
                "Maximum Exponent",
                numberFormat.format(lastRow.exponent),
                "Ukuran input terbesar"
            )
        );

        summary.appendChild(
            createBenchmarkStat(
                "Time Unit",
                "Nanoseconds",
                "Satuan waktu pengujian"
            )
        );

        summary.appendChild(
            createBenchmarkStat(
                "Measurement",
                "Median",
                "Metode pengukuran waktu"
            )
        );

        benchmarkContent.appendChild(summary);


        // =================================
        // RINGKASAN SPEEDUP
        // =================================

        const speedupHeading = createElement(
            "div",
            "benchmark-section-heading"
        );

        speedupHeading.appendChild(
            createElement(
                "h3",
                "",
                "Maximum Input Performance"
            )
        );

        speedupHeading.appendChild(
            createElement(
                "p",
                "",
                "Perbandingan pada eksponen terbesar: " +
                numberFormat.format(lastRow.exponent)
            )
        );

        benchmarkContent.appendChild(speedupHeading);

        const speedupGrid = createElement(
            "div",
            "benchmark-speedup-grid"
        );

        speedupGrid.appendChild(
            createBenchmarkStat(
                "Iterative Speedup",
                decimalFormat.format(speedupIteratif) + "x",
                "Naive Iteratif dibanding Fast Iteratif"
            )
        );

        speedupGrid.appendChild(
            createBenchmarkStat(
                "Recursive Speedup",
                decimalFormat.format(speedupRekursif) + "x",
                "Naive Rekursif dibanding Fast Rekursif"
            )
        );

        benchmarkContent.appendChild(speedupGrid);


        // =================================
        // SERI ALGORITMA
        // =================================

        const runtimeSeries = [

            {
                key: "naiveIterative",
                name: "Naive Iteratif",
                color: "#d28a57"
            },

            {
                key: "naiveRecursive",
                name: "Naive Rekursif",
                color: "#d9a16e"
            },

            {
                key: "fastIterative",
                name: "Fast Iteratif",
                color: "#267c5e"
            },

            {
                key: "fastRecursive",
                name: "Fast Rekursif",
                color: "#60a98a"
            }

        ];


        // =================================
        // GRAFIK RUNTIME
        // =================================

        const runtimeChart = createBenchmarkLogChart(
            rows,
            runtimeSeries,
            "exponent",
            "Ukuran Eksponen (log)",
            "Waktu Eksekusi (ns, log)",
            "Grafik perbandingan runtime empat algoritma dengan skala logaritmik"
        );

        benchmarkContent.appendChild(
            createBenchmarkChartPanel(
                "Runtime Comparison",
                "Perbandingan waktu eksekusi empat algoritma. Kedua sumbu menggunakan skala logaritmik agar seluruh tren dapat terlihat.",
                runtimeChart,
                runtimeSeries
            )
        );


        // =================================
        // MENGHITUNG SPEEDUP
        // =================================

        const speedupRows = rows.map(
            function (row) {

                return {

                    exponent: Number(row.exponent),

                    iterativeSpeedup:
                        Number(row.naiveIterative) /
                        Number(row.fastIterative),

                    recursiveSpeedup:
                        Number(row.naiveRecursive) /
                        Number(row.fastRecursive)

                };

            }
        );


        const speedupSeries = [

            {
                key: "iterativeSpeedup",
                name: "Iterative Speedup",
                color: "#277e61"
            },

            {
                key: "recursiveSpeedup",
                name: "Recursive Speedup",
                color: "#d28a57"
            }

        ];


        // =================================
        // GRAFIK SPEEDUP
        // =================================

        const speedupChart = createBenchmarkLogChart(
            speedupRows,
            speedupSeries,
            "exponent",
            "Ukuran Eksponen (log)",
            "Speedup (kali, log)",
            "Grafik perbandingan speedup iteratif dan rekursif",
            1
        );

        benchmarkContent.appendChild(
            createBenchmarkChartPanel(
                "Speedup Analysis",
                "Speedup dihitung dari waktu Naive dibagi waktu Fast. Nilai di atas 1x berarti Fast Exponentiation lebih cepat.",
                speedupChart,
                speedupSeries
            )
        );


        // =================================
        // TABEL HASIL BENCHMARK
        // =================================

        benchmarkContent.appendChild(
            createElement(
                "h3",
                "benchmark-table-title",
                "Detailed Benchmark Results"
            )
        );

        benchmarkContent.appendChild(
            createBenchmarkTable(rows)
        );


        // =================================
        // CATATAN ANALISIS
        // =================================

        const note = createElement(
            "div",
            "benchmark-note"
        );

        note.appendChild(
            createElement(
                "strong",
                "",
                "Catatan Analisis"
            )
        );

        note.appendChild(
            createElement(
                "p",
                "",
                "Semakin besar eksponen, Fast Exponentiation menunjukkan peningkatan efisiensi waktu pada dataset eksperimen ini. Pada eksponen kecil, overhead implementasi dapat menyebabkan Fast Exponentiation belum tentu lebih cepat. Speedup dihitung dari hasil pengukuran aktual, bukan hanya dari kompleksitas teoritis."
            )
        );

        benchmarkContent.appendChild(note);
    }


    // =====================================
    // 19. MEMANGGIL BENCHMARK API
    // =====================================

    async function loadBenchmark(forceReload = false) {

        if (
            benchmarkLoaded &&
            !forceReload
        ) {
            return;
        }

        if (
            !benchmarkReloadButton ||
            !benchmarkStatus ||
            !benchmarkContent
        ) {
            console.error(
                "Elemen Benchmark tidak ditemukan di index.html."
            );

            return;
        }

        benchmarkReloadButton.disabled = true;

        benchmarkReloadButton.textContent =
            "Memuat...";

        benchmarkStatus.textContent =
            "Sedang mengambil eksperimen dari backend C++...";

        benchmarkStatus.className =
            "benchmark-status loading";

        try {

            const response = await fetch(
                "/api/benchmark"
            );

            const data = await response.json();

            if (!response.ok) {

                throw new Error(
                    data.error ||
                    "Gagal mengambil data benchmark."
                );

            }

            if (
                data.success !== true ||
                !Array.isArray(data.data) ||
                data.data.length === 0
            ) {

                throw new Error(
                    data.error ||
                    "Data benchmark tidak valid."
                );

            }

            renderBenchmark(data);

            benchmarkLoaded = true;

            benchmarkStatus.textContent =
                "Berhasil memuat " +
                data.count +
                " eksperimen menggunakan pengukuran median.";

            benchmarkStatus.className =
                "benchmark-status success";

            console.log(
                "Benchmark berhasil dimuat:",
                data
            );

        }
        catch (error) {

            console.error(
                "Benchmark API:",
                error
            );

            benchmarkLoaded = false;

            benchmarkStatus.textContent =
                "Gagal memuat benchmark: " +
                error.message;

            benchmarkStatus.className =
                "benchmark-status error";

            benchmarkContent.replaceChildren();

            const errorPanel = createElement(
                "div",
                "empty-state"
            );

            errorPanel.appendChild(
                createElement(
                    "div",
                    "empty-icon",
                    "!"
                )
            );

            errorPanel.appendChild(
                createElement(
                    "h3",
                    "",
                    "Benchmark Gagal Dimuat"
                )
            );

            errorPanel.appendChild(
                createElement(
                    "p",
                    "",
                    error.message
                )
            );

            benchmarkContent.appendChild(errorPanel);

        }
        finally {

            benchmarkReloadButton.disabled = false;

            benchmarkReloadButton.textContent =
                "Muat Ulang Data";

        }
    }


    // =====================================
    // 20. TOMBOL MUAT ULANG BENCHMARK
    // =====================================

    if (benchmarkReloadButton) {

        benchmarkReloadButton.addEventListener(
            "click",
            function () {

                loadBenchmark(true);

            }
        );

    }


    // =====================================
    // 21. INISIALISASI WEBSITE
    // =====================================

    async function initializeWebsite() {

        console.log(
            "Amazon Growth Analyzer berhasil dimuat."
        );

        const backendReady = await checkBackend();

        if (backendReady) {

            await loadDashboard();

        }

    }

    initializeWebsite();

});
