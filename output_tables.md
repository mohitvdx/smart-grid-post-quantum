# Smart Grid Simulation Output Tables

## Table 1: Detailed Timings for 5 Smart Meters per Fog Node (ms)

| Fog Node | Encryption (ms)<br/><sub><code>enc = total_enc / (cycles × meters)</code></sub> | Auth Tag (ms)<br/><sub><code>tag = total_tag / (cycles × meters)</code></sub> | Auth Verification (ms)<br/><sub><code>authv = total_authv / (cycles × pkts)</code></sub> | Aggregation (ms)<br/><sub><code>agg = total_agg / cycles</code></sub> |
|:--------:|:----------------:|:--------------:|:---------------------:|:----------------:|
| 1 | <b>0.088</b> | <b>0.001</b> | <b>0.018</b> | <b>0.006</b> |
| 2 | <b>0.172</b> | <b>0.003</b> | <b>0.044</b> | <b>0.020</b> |
| 3 | <b>0.100</b> | <b>0.002</b> | <b>0.018</b> | <b>0.007</b> |
| 4 | <b>0.170</b> | <b>0.006</b> | <b>0.063</b> | <b>0.014</b> |
| 5 | <b>0.146</b> | <b>0.004</b> | <b>0.055</b> | <b>0.015</b> |
| 6 | <b>0.119</b> | <b>0.003</b> | <b>0.018</b> | <b>0.005</b> |

| Control Center | Auth (all fogs, ms)<br/><sub><code>cc_auth = total_cc_auth / cycles</code></sub> | Aggregation (ms)<br/><sub><code>cc_agg = total_cc_agg / cycles</code></sub> | Decryption (ms)<br/><sub><code>cc_dec = total_cc_dec / cycles</code></sub> |
|:-------------:|:-------------------:|:----------------:|:---------------:|
| CC | <b>0.010</b> | <b>0.009</b> | <b>0.049</b> |

---

## Table 2: Timings for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
| Smart Meters | Encryption Time (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag Time (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> |
|:------------:|:----------------------------------:|:--------------------------------:|:--------------------------------------:|
| 10 | <b>31.140</b> | <b>0.002</b> | <b>0.373</b> |
| 20 | <b>62.710</b> | <b>0.004</b> | <b>0.694</b> |
| 30 | <b>87.838</b> | <b>0.006</b> | <b>1.078</b> |
| 40 | <b>126.183</b> | <b>0.008</b> | <b>1.427</b> |
| 50 | <b>145.380</b> | <b>0.010</b> | <b>1.710</b> |

---

## Table 3: Computation and Cryptography Time for 100, 200, 300, 400, 500 Operations (ms)

| Operations | Encryption (ms)<br/><sub><code>enc = N × avg_enc</code></sub> | Auth Tag (ms)<br/><sub><code>tag = N × avg_tag</code></sub> | Fog Auth Verif (ms)<br/><sub><code>authv = N × avg_authv</code></sub> | Aggregation (ms)<br/><sub><code>agg = N × avg_agg</code></sub> | Decryption (ms)<br/><sub><code>dec = N × avg_dec</code></sub> |
|:----------:|:----------------------------------:|:-------------------------------:|:--------------------------------------:|:-----------------------------------:|:-----------------------------------:|
| 100 | <b>290.336</b> | <b>0.020</b> | <b>3.738</b> | <b>1.177</b> | <b>0.054</b> |
| 200 | <b>614.556</b> | <b>0.040</b> | <b>7.373</b> | <b>2.198</b> | <b>0.107</b> |
| 300 | <b>942.126</b> | <b>0.062</b> | <b>11.211</b> | <b>3.495</b> | <b>0.163</b> |
| 400 | <b>1228.722</b> | <b>0.077</b> | <b>14.823</b> | <b>4.430</b> | <b>0.223</b> |
| 500 | <b>1500.344</b> | <b>0.100</b> | <b>18.422</b> | <b>5.783</b> | <b>0.257</b> |

---

## Table 4: End-to-End and Transmission Breakdown for 10, 20, 30, 40, 50 Smart Meters (ms)

| Smart Meters | Meter→Fog Comm (ms)<br/><sub><code>comm1 = (tot_m2f × N) / tot_meters</code></sub> | Fog→CC Comm (ms)<br/><sub><code>comm2 = (tot_f2cc × N) / tot_meters</code></sub> | Total Time (ms)<br/><sub><code>total = comm1 + comm2 + enc + tag + agg + dec + cc_auth + cc_agg</code></sub> |
|:------------:|:-----------------------------------------------------:|:-----------------------------------------------:|:---------------------------------------------------------------:|
| 10 | <b>0.088</b> | <b>0.006</b> | <b>812.937</b> |
| 20 | <b>0.175</b> | <b>0.013</b> | <b>813.031</b> |
| 30 | <b>0.263</b> | <b>0.019</b> | <b>813.125</b> |
| 40 | <b>0.350</b> | <b>0.026</b> | <b>813.219</b> |
| 50 | <b>0.438</b> | <b>0.032</b> | <b>813.313</b> |

---
