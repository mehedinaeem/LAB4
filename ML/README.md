# CSE 426 — Machine Learning Lab: All 20 Solutions

Solutions to every problem in **CSE 426 _ Machine Learning Lab _ Problems List.docx**.
The source lists titles but supplies no datasets, schemas, numerical inputs, or prescribed outputs. The included records are reproducible **educational sample data**, not real student, salary, housing, or patient observations. Salary and price use arbitrary currency units. SMS/email examples use a small handcrafted text corpus; they are demonstrations, not evidence of real-world spam performance.

## Run

Python 3.11 or later is recommended.

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
python solutions/lab.py all
python solutions/lab.py 14
```

Alternatively, open `CSE426_All_Solutions.ipynb` in Jupyter or VS Code, select the environment containing the requirements, and run the cells from top to bottom. Launch the notebook with this project as the working directory. To install a notebook interface separately, use `pip install notebook ipykernel`.

The first run creates missing sample datasets in `data/`. Scripts preserve existing datasets when all six are present. To regenerate the entire sample set deliberately:

```bash
python -c "from solutions.lab import create_datasets; create_datasets()"
```

The exact versions used for verification are recorded in `requirements-lock.txt`; install them with `pip install -r requirements-lock.txt` to reproduce this environment.

All algorithms and runnable solutions are in `solutions/lab.py`. The notebook includes explanations and one execution cell per problem. Results, figures, and exported tables go to `outputs/`. `outputs/all_results.txt`, when present, contains the complete verified run.

## Solutions and reasoning

### 01 — Create and write CSV using csv and Pandas

`csv.writer(...).writerows(...)` writes a header and rows using Python's standard library. Open with `newline=''` to avoid extra blank lines and `encoding='utf-8'` for consistent text encoding. `DataFrame.to_csv(..., index=False)` writes the same table without an unwanted index column. Both files are read back and printed.

### 02 — Central tendency and dispersion

For values `[10, 12, 12, 14, 16, 18, 20]`, mean = 14.571429, median = 14, and mode = 12. Population variance = 11.102041, population standard deviation = 3.331973; sample variance = 12.952381, sample standard deviation = 3.598942 (rounded).

Mean is `sum(x)/n`. For sorted observations the median is the middle value, or the average of the two middle values for even n. Modes are the most frequent values; `multimode` handles ties. Population variance is `sum((x-mean)**2)/n`; sample variance divides by `n-1`. Standard deviation is the square root of variance. Use population formulas for the complete population and sample formulas to estimate population variability from a sample.

### 03 — Statistics, Math, NumPy, SciPy

Demonstrates descriptive statistics, square root, factorial, natural logarithm, vectorized arithmetic, dot products, z-scores and normal-distribution probabilities. NumPy variance defaults to population variance (`ddof=0`); use `ddof=1` for sample variance. SciPy `stats.describe` reports sample variance by default. Z-scores express distance from the mean in standard-deviation units.

### 04 — Pandas and Matplotlib

Uses Pandas to group students by pass status and compute counts, means and standard deviations. A scatter plot shows study time against exam score; a histogram displays the score distribution. The program saves the figure rather than requiring a graphical desktop.

### 05 — Dataset inspection

Uses `head`, `tail`, `shape`, `info`, `describe`, missing-value counts, duplicate counts, class frequencies and boolean filtering. Inspect types and target balance before model building; an identifier or a string-coded number may need special treatment in a real dataset.

### 06 — Missing data and cleaning

Removes exact duplicate records, converts attendance outside 0–100 into missing values, and drops records with missing targets. Splits the data before learning imputation values: median for numeric predictors and mode for categorical predictors. Applies the training-fitted cleaner to the test set and exports both sets. `exam_score` is excluded when predicting `passed`, because it directly defines that target. Do not impute or scale the entire dataset before splitting.

### 07 — SMS text feature engineering

Splits raw messages, learns a TF-IDF vocabulary on training messages only, and transforms the test messages using that vocabulary. Uses unigrams and bigrams. Term frequency captures word occurrence; inverse document frequency reduces the weight of words common across training documents. Sparse matrices avoid allocating a dense word table. A Naïve Bayes classifier demonstrates using these features for detection.

### 08 — Correlation-based feature selection

Computes each numeric predictor's Pearson correlation with the training exam score and selects features with absolute correlation at least 0.2. Fits linear regression using selected predictors and reports holdout MAE, RMSE and R². Pearson correlation captures linear association; a low value does not rule out nonlinear predictive value. `passed` must also be excluded when predicting the score because it is derived from that score. Feature selection thresholds must be chosen without consulting the holdout.

### 09 — Chi-square feature selection

Uses nonnegative word-count features and `SelectKBest(chi2, k=15)` to find terms associated with spam/ham labels. Vocabulary learning and selection occur inside the training pipeline. A large chi-square statistic indicates stronger dependence on the class; it does not establish causation. Standardized negative values are unsuitable for this selector.

### 10 — Mutual information

Ranks continuous student predictors using `mutual_info_classif` against pass/fail, keeps three features, scales them and fits logistic regression. Mutual information can detect nonlinear dependence that Pearson correlation misses. Estimates depend on sample size and estimator settings; a zero estimate is not proof of independence. All selection occurs on training data.

### 11 — Min-max normalization

Transforms each value as `(x - training_min)/(training_max - training_min)`. Training data map into [0, 1]; test values can fall outside that range when they exceed the training extrema. `MinMaxScaler` handles constant columns. The scaler learns only from training data; exported tables contain the transformed predictors.

### 12 — Train/test splitting

Reserves 20% as a holdout and stratifies by pass/fail so class proportions remain similar. A fixed random seed makes results reproducible. An assertion verifies disjoint row indices. Numeric scaling and categorical encoding are fitted through a pipeline after splitting. The holdout measures generalization to unseen rows under the sample's assumptions.

### 13 — Impact of split ratios

Compares test fractions 10%, 20%, 30% and 40% across 20 reproducible stratified splits, reporting accuracy mean and sample standard deviation. Smaller test sets have noisier estimates; larger test sets leave fewer examples for training. Splits overlap, so the spread is descriptive, not an independent confidence interval. The best ratio in this experiment is not universally optimal, and selecting one from these results requires a fresh final evaluation set.

### 14 — Simple linear regression: salary

Fits `salary = intercept + coefficient × experience_years` using training data, evaluates unseen observations and predicts salary for five years of experience. The fitted line is plotted with training and test points. The coefficient estimates salary change per additional year in the sample; extrapolation beyond the observed range is unsupported.

### 15 — Linear regression: house price

Fits price from area, bedroom count and house age, prints coefficients, reports holdout errors and predicts a sample house. This is multiple linear regression, a linear-regression model with several predictors. Coefficients describe one predictor's effect while other included predictors are held fixed. A real housing model would also need location and other relevant attributes.

### 16 — Multiple regression: exam score

Fits exam score from study hours, attendance, previous score and sleep hours. Prints the intercept and coefficients, evaluates holdout predictions, and predicts a new student's score. Raw linear predictions can exceed the valid score range; the solution reports them transparently rather than silently clipping evaluation results.

### 17 — Binary classification: pass/fail

Defines passing as score >= 60, then predicts the class using only pre-exam predictors. A pipeline imputes values, scales numeric features, one-hot encodes internet access and fits logistic regression. Logistic regression models `P(pass) = 1/(1+exp(-z))`, where z is a learned linear combination of transformed inputs. Predictions use the default 0.5 threshold.

### 18 — Logistic regression: heart disease

Uses explicitly simulated age, blood pressure, cholesterol and exercise-angina variables. Standardizes predictors inside a logistic-regression pipeline and reports classification metrics plus ROC AUC. These results demonstrate an algorithm only; they establish no clinical validity. Real clinical data require appropriate provenance, definitions, validation and evaluation.

### 19 — Naïve Bayes: email spam

Reuses the handcrafted short-message corpus as illustrative email bodies. Combines TF-IDF with multinomial Naïve Bayes and Laplace smoothing (`alpha=1`). Bayes' rule compares class probabilities from term evidence; the model assumes conditional independence of features given the class. The fitted pipeline predicts two new example messages. The small vocabulary and toy holdout cannot establish production performance.

### 20 — Complete student-performance pipeline

Treats performance as binary pass/fail, consistent with the requested classification algorithms. Reserves a stratified 20% holdout, then compares Logistic Regression, KNN, Decision Tree, Random Forest and SVM using five-fold stratified cross-validation on the training portion. Each fold independently fits its imputer, scaler and encoder. Selects the highest mean cross-validation accuracy, refits on the full training portion and evaluates the chosen model once on the holdout. Saves the comparison, chart and final predictions. Model settings are fixed rather than tuned on the test set. If student records represent repeated students or time periods, use group-aware or temporal splits instead.

## Interpreting output

For regression, MAE is average absolute prediction error, RMSE penalizes larger errors more strongly, and R² compares against predicting the test mean (it can be negative). Errors retain the target's units.

For classification, precision is `TP/(TP+FP)`, recall is `TP/(TP+FN)`, F1 is their harmonic mean, and accuracy is the fraction correct. Confusion-matrix rows are true classes and columns are predicted classes, sorted by label. Numeric labels use 0 = fail/no disease and 1 = pass/disease; text labels are `ham`, `spam`. ROC AUC evaluates ranking across thresholds. When denominators are zero, reports use `zero_division=0`.

Fixed random seeds make data generation and splits reproducible. Small numerical differences may occur across dependency versions. No performance numbers are hardcoded as claimed experimental outcomes: run the programs or inspect the recorded run for measured results.
